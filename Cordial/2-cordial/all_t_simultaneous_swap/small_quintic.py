"""Complete finite histogram lemma and a constructive theorem at n=10,11."""
from fractions import Fraction
from pathlib import Path
import json
import sys

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'variance_general_t'))
from conditional_quartic import construct_average_bounded
from vector_obstructions import histogram_vectors,reachable
sys.path.insert(0,str(ROOT.parent/'general_t_attack'))
from verify import recover

def finite_lemma():
    result=[]
    for n,p,r,h,limit in ((10,5,4,10,Fraction(140,3)),(11,6,5,14,Fraction(65))):
        average=Fraction(5*r,1)+Fraction(20*r*(r-1),n-1)
        assert average==limit
        vectors=[];bad=[]
        # Independent recursion enumerates all six multiplicities directly.
        def visit(prefix,left,total,phi):
            value=len(prefix)
            if value==5:
                hist=prefix+[left]
                if total+5*left!=5*r or phi+25*left>limit:return
                values=[j for j,count in enumerate(hist) for _ in range(count)]
                sums=[{0}]+[set() for _ in range(p)]
                for i,x in enumerate(values):
                    for size in range(min(p,i+1),0,-1):sums[size].update(s+x for s in sums[size-1])
                record={'histogram':hist,'phi':phi+25*left,'target_present':h in sums[p],
                        'p_sums':sorted(sums[p])}
                vectors.append(record)
                if h not in sums[p]:bad.append(hist)
                assert bool(reachable(hist,p,h))==(h in sums[p])
                return
            for count in range(left+1):
                visit(prefix+[count],left-count,total+value*count,phi+value*value*count)
        visit([],n,0,0)
        independent=[hist for hist,phi in histogram_vectors(n,5,r) if phi<=limit]
        assert {tuple(x['histogram']) for x in vectors}=={tuple(x) for x in independent}
        if n==10:assert not bad
        else:assert bad==[[0,0,10,0,0,1]]
        result.append({'n':n,'p':p,'r':r,'target':h,'phi_bound':str(limit),'histograms':vectors,'bad':bad})
    return result

def quintic_target(rows,initial=None):
    n=len(rows)
    assert n in (10,11) and all(row.bit_count()==5 for row in rows)
    p,r,h=(5,4,10) if n==10 else (6,5,14)
    T=construct_average_bounded(rows,r) if initial is None else initial
    assert T.bit_count()==r
    values=[(row&T).bit_count() for row in rows]
    assert sum(x*x for x in values)<=Fraction(5*r,1)+Fraction(20*r*(r-1),n-1)
    S=recover(values,p,h)
    if S is not None:return S,T,False
    assert n==11 and sorted(values)==[2]*10+[5]
    special=values.index(5)
    # Cross-column overlaps average two, so some exchange changes at most six rows.
    candidates=[]
    for c in range(n):
        if not T>>c&1:continue
        for d in range(n):
            if T>>d&1:continue
            intersection=sum((row>>c&1) and (row>>d&1) for row in rows)
            if intersection>=2:candidates.append((c,d))
    assert candidates
    c,d=candidates[0]
    outgoing={i for i,row in enumerate(rows) if row>>c&1}
    incoming={i for i,row in enumerate(rows) if row>>d&1}
    assert 1<=len(outgoing-incoming)<=3
    T=T^(1<<c)^(1<<d)
    values=[(row&T).bit_count() for row in rows]
    unchanged=[i for i,value in enumerate(values) if value==2]
    assert len(unchanged)>=5 and values[special]==4
    S=(1<<special)|sum(1<<i for i in unchanged[:5])
    assert S.bit_count()==p and sum(values[i] for i in range(n) if S>>i&1)==h
    return S,T,True

def main():
    lemma=finite_lemma()
    print([(x['n'],len(x['histograms']),x['bad']) for x in lemma],flush=True)
    (ROOT/'small_quintic_lemma.json').write_text(json.dumps({'status':'PASS','cases':lemma},indent=2),encoding='utf-8')

if __name__=='__main__':main()
