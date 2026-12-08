"""Human-readable finite tables underlying the new all-parameter claims."""
import json
from pathlib import Path
from general_t2 import verify,build_edges
ROOT=Path(__file__).resolve().parent
def main():
    cs=json.loads((ROOT/'results'/'proved_periodic_catalog.json').read_text())
    lines=['# فرمول‌های پارامتریِ تأییدشده — مرحلهٔ تازه','',
    'این جدول کافی بودن فرمول‌ها را ثابت می‌کند؛ طبقه‌بندیِ لازم و کافی نیست. برای هر سطر، n مجموع اجزای parts است. هر جزء r یعنی یک دور C_(2r). شماره‌گذاری در هر مؤلفه از صفر است و B_i به C_i و C_(i+1 mod r) وصل می‌شود.','',
    'در همهٔ سطرهای این نسخه m=2h و k>=k_min است. فرمول مشترک:','',
    '```text','A_(2v)   = n(k+4+2v),','A_(2v+1) = n(k+4+2v)-1,       0<=v<h,','B_i = 2*beta_i,','C_i = a_i*k+c_i,','D = [d] + [delta+n*l : 0<=l<k-1].','```','',
    'beta و زوج‌های (a_i,c_i) و d و delta در هر سطر صریحاً آمده‌اند. با تعویض مؤلفه‌به‌مؤلفهٔ دو سمت، اندازهٔ بیرونیِ زوج می‌تواند k باشد. در هستهٔ تک‌دوری حالتِ اندازهٔ بیرونیِ ۱ نیز از قضیهٔ connected_one_outer.py پوشش دارد؛ بنابراین برای تمام nهای تک‌دوریِ این جدول، اگر یکی از دو اندازهٔ بیرونی زوج یا برابر ۱ باشد فرمول داریم.','',
    'اثبات عمومی: PROOFS_periodic_certificates.md. تطبیقِ دو چندمجموعهٔ متناهی در periodic_prefix.certify تمام مقادیر نامتناهی پارامتر را ثابت می‌کند. آزمون عددی مکمل آن است.','']
    for c in cs:
        assert c['m0']==c['B_step']==2 and 'A_affine' not in c
        pref=c.get('D_affine',[[0,d] for d in c.get('D_fixed',[])])
        assert len(pref)==1 and pref[0][0]==0
        lines+=['## parts='+str(c['parts'])+', k_min='+str(c['proof']['k_min']),'','```text','beta = '+str(c['B_order']),'(a_i,c_i) = '+str(c['C_affine']),'d = '+str(pref[0][1])+', delta = '+str(c['D_start']),'```','']
    (ROOT/'documents/research-notes/PROVED_PERIODIC_FORMULAS_FA.md').write_text('\n'.join(lines),encoding='utf-8')
    fixed=json.loads((ROOT/'results'/'proved_fixed_outer_catalog.json').read_text())
    selected=[]
    for c in fixed:
        p=c['parts'];k=c['k'];m=c['m0'];g=c['B_step']
        if (p==[2,3] and ((k==1 and m in [1,2] and g==2) or (k in [2,3,4,6] and m in [2,3] and g==2) or (k==5 and m==g==1))) or (p==[5] and g==2 and ((k==3 and m==1) or (k in [5,7] and m==3))):selected.append(c)
    assert len(selected)==14
    out=['# n=5: explicit formulas through a proved finite seed table','',
    'Both possible cores are covered for all positive m,k with min(m,k)<=6. For the connected core C10 the bound improves to min(m,k)<=8. These are unbounded theorems in the other parameter, not finite numerical censuses.','',
    'For a table row with seed size m0, fixed k and B step g, retain the displayed B,C,D and the seed A labels. For m=m0+g*a add A labels','',
    '    q0+v*g*n-e,  1<=v<=a, 0<=e<g,  q0=n(m0+k+2), n=5.','',
    'Every added block contributes exactly the next gn edge differences, because its B set is {0,g,...,g(n-1)}. All new labels exceed q0 and remain distinct. Component-wise layer reversal gives the symmetric formula. This is the outer-extension proof, not extrapolation.','',
    'For core (2,3), rows k=1 cover both m parities; their reversals also give m=1 at every k. For k=2,3,4,6 the m0=2 row covers even m and m0=3 covers odd m>=3, while m=1 is already covered. For k=5 the g=1 row covers every m directly. This proves min(m,k)<=6.','',
    'For core (5), the known one-outer and even-outer theorems handle m=1, k=1, and every even outer size. Rows k=3,5,7 cover the remaining odd m, using the one-outer theorem for m=1 when a row starts at m0=3. Reversal proves min(m,k)<=8. Larger both-odd cases remain open here.','',
    'Each seed below is an explicit finite proof certificate: the three displayed edge multisets are pairwise disjoint and their union is [1,q0]. The arrays suffice to verify each identity by integer subtraction; no search assumption is used.','']
    for c in selected:
        A,B,C,D=c['layers'];m=c['m0'];k=c['k'];q=5*(m+k+2);p=c['parts']
        assert verify(m,k,p,A+B+C+D)
        ab=sorted(abs(a-b) for a in A for b in B);cd=sorted(abs(a-b) for a in C for b in D);flat=A+B+C+D
        es=build_edges(m,k,p);core=sorted(abs(flat[a]-flat[b]) for a,b in es[m*5:m*5+10])
        assert sorted(ab+core+cd)==list(range(1,q+1))
        out+=['## parts='+str(p)+', m0='+str(m)+', k='+str(k)+', g='+str(c['B_step']),'','```text','A = '+str(A),'B = '+str(B),'C = '+str(C),'D = '+str(D),'AB differences   = '+str(ab),'core differences = '+str(core),'CD differences   = '+str(cd),'q0 = '+str(q),'```','']
    (ROOT/'documents/proofs/PROOFS_n5_frontier.md').write_text('\n'.join(out),encoding='utf-8')
    print('Wrote',len(cs),'periodic formula rows and',len(selected),'finite proof seeds')
if __name__=='__main__':main()
