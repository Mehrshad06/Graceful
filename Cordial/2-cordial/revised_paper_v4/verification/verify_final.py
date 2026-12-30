"""Recover and directly recount all four outer bases on the recorded sample."""
from collections import Counter
from itertools import combinations
from pathlib import Path
import csv
import json
import sys

ROOT=Path(__file__).resolve().parents[1]
BASE=ROOT.parent
sys.path.insert(0,str(BASE/'general_t_attack'))
from search import circulant, mask, validate
from verify import recount, recover, row_target
sys.path.insert(0,str(BASE/'variance_general_t'))
from conditional_quartic import construct_average_bounded
from quartic_check import half_target

def get_target(rows,initial=None):
    n,t=validate(rows)
    name,p,r,h=row_target(n,t)
    def try_T(chosen):
        selected=recover([(row&chosen).bit_count() for row in rows],p,h)
        return None if selected is None else (selected,chosen)
    chosen=(1<<r)-1 if initial is None else initial
    found=try_T(chosen)
    if found:return found
    for c in range(n):
        if not chosen>>c&1:continue
        for d in range(n):
            if chosen>>d&1:continue
            found=try_T(chosen^(1<<c)^(1<<d))
            if found:return found
    for cols in combinations(range(n),r):
        found=try_T(mask(cols))
        if found:return found
    raise AssertionError((n,t,'No target'))

def main():
    inputs=json.loads((BASE/'variance_general_t/inputs.json').read_text(encoding='utf-8'))['records']
    global_results={int(x['id']):x for x in csv.DictReader((BASE/'variance_general_t/global_minima.csv').open())}
    counts=Counter()
    certificates=[]
    for item in inputs:
        rows=item['rows'];n,t=validate(rows)
        selected,chosen=get_target(rows,int(global_results[item['id']]['first_T']))
        witnesses=[]
        for m,k in ((2,2),(1,2),(1,1),(2,1)):
            forbidden=(m%2 and k%2 and t%2 and n%4==2) or (m%2 and n%2 and k%2 and t%4==0)
            if forbidden:
                counts['parity_obstruction_instances']+=1
                continue
            actual_S,actual_T=selected,chosen
            if item['row']=='R' and (m,k)==(2,1):
                transpose=[mask(i for i,row in enumerate(rows) if row>>j&1) for j in range(n)]
                trans_S,trans_T=get_target(transpose)
                actual_S,actual_T=trans_T,trans_S
            witness=recount(rows,actual_S,actual_T,m,k)
            assert witness is not None
            witnesses.append(witness)
            counts['direct_positive_instances']+=1
        counts['connectors']+=1
        if n==10 and t==5:
            counts['first_open_connectors']+=1
            counts['first_open_positive_instances']+=len(witnesses)
            counts['first_open_obstruction_instances']+=4-len(witnesses)
        certificates.append({'id':item['id'],'n':n,'t':t,'witnesses':witnesses})
    # Exhaustively check every circulant difference set through n=10.
    for n in range(1,11):
        for differences in range(1<<n):
            rows=circulant(n,[i for i in range(n) if differences>>i&1])
            S,T=get_target(rows)
            for m,k in ((2,2),(1,2),(1,1),(2,1)):
                t=differences.bit_count()
                forbidden=(m%2 and k%2 and t%2 and n%4==2) or (m%2 and n%2 and k%2 and t%4==0)
                if forbidden:continue
                if row_target(n,t)[0]=='R' and (m,k)==(2,1):
                    trans=[mask(i for i,row in enumerate(rows) if row>>j&1) for j in range(n)]
                    a,b=get_target(trans)
                    witness=recount(rows,b,a,m,k)
                else:witness=recount(rows,S,T,m,k)
                assert witness is not None
                counts['circulant_positive_instances']+=1
            counts['circulant_difference_sets']+=1
    # Recheck the new analytic construction, including all previously stored cases.
    quartic=json.loads((BASE/'variance_general_t/conditional_results.json').read_text(encoding='utf-8'))['certificates']
    for item in quartic:
        rows=item['rows'];n=len(rows)
        T=construct_average_bounded(rows,n//2)
        S,T,_=half_target(rows,T)
        assert sum((row&T).bit_count() for i,row in enumerate(rows) if S>>i&1)==n
        comp=[((1<<n)-1)^row for row in rows]
        for m,k in ((2,2),(1,2),(1,1),(2,1)):
            assert recount(comp,S,T,m,k) is not None
            counts['analytic_complement_positive_instances']+=1
            if not (n%2 and m==k==1):
                assert recount(rows,S,T,m,k) is not None
                counts['analytic_quartic_positive_instances']+=1
        counts['analytic_quartic_connectors']+=1
    design=circulant(11,[1,3,4,5,9]);T=mask([0,1,2,6,9]);T2=mask([1,2,3,6,9])
    before=[(row&T).bit_count() for row in design]
    after=[(row&T2).bit_count() for row in design]
    assert sorted(before)==[2]*10+[5]
    assert {sum(before[i] for i in chosen) for chosen in combinations(range(11),6)}=={12,15}
    assert sum(x*x for x in before)==sum(x*x for x in after)==65
    assert sum(after[:6])==14
    columns=[{i for i,row in enumerate(design) if row>>j&1} for j in range(11)]
    assert all(len(columns[i]&columns[j])==2 for i in range(11) for j in range(i))
    assert all(sum((row&mask(cols)).bit_count()**2 for row in design)==65 for cols in combinations(range(11),5))
    result={'status':'PASS','counts':dict(counts),'discrepancies':0,
            'design':{'rows':design,'T':T,'T_after':T2,'weights_before':before,'weights_after':after,
                      'S_after':mask(range(6)),'h':14,'phi':65},'sample_certificates':certificates}
    (ROOT/'verification/final_results.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps({'status':'PASS','counts':dict(counts),'discrepancies':0}),flush=True)

if __name__=='__main__':main()
