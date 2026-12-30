"""Independent exact subset-sum and direct-edge checks of the reduction."""
from itertools import combinations, product
from pathlib import Path
from collections import Counter
import csv
import json
from search import circulant, find, gap, mask, projective, validate

ROOT=Path(__file__).resolve().parent
COUNTS=Counter()

def spectrum(weights):
    n=len(weights)
    states=[{0}]+[set() for _ in range(n)]
    for i,w in enumerate(weights):
        for p in range(i+1,0,-1):
            states[p].update(z+w for z in states[p-1])
    return states

def recover(weights,p,h):
    states={(0,0):0}
    for i,w in enumerate(weights):
        added={}
        for (size,total),selected in states.items():
            key=(size+1,total+w)
            if size<p and total+w<=h and key not in states:
                added[key]=selected | (1<<i)
        states.update(added)
    return states.get((p,h))

def row_target(n,t):
    if n%2==0:
        if (n*t)%4==0:
            return 'P',n//2,n//2,n*t//4
        return 'R',n//2,n//2-1,t*(n-2)//4
    if t%2:
        eta=1 if (n*t)%4==1 else -1
        return 'Q',(n+1)//2,(n-1)//2,(n*t-eta)//4
    if t%4==2:
        return 'S',(n-1)//2,(n-1)//2,(t*(n-2)+2)//4
    return 'T',(n+1)//2,(n-1)//2,n*t//4

def recount(rows,selected,columns,m,k):
    n=len(rows)
    b=[selected>>i&1 for i in range(n)]
    c=[columns>>j&1 for j in range(n)]
    for a_ones,d_ones in product(range(m+1),range(k+1)):
        a=[1]*a_ones+[0]*(m-a_ones)
        d=[1]*d_ones+[0]*(k-d_ones)
        labels=a+b+c+d
        if abs(2*sum(labels)-len(labels))>1: continue
        edges=[x^y for x in a for y in b]
        edges.extend(b[i]^c[j] for i,row in enumerate(rows) for j in range(n) if row>>j&1)
        edges.extend(x^y for x in c for y in d)
        if abs(2*sum(edges)-len(edges))<=1:
            return {'m':m,'k':k,'A1':a_ones,'D1':d_ones,'S':selected,'T':columns,
                    'V1':sum(labels),'V0':len(labels)-sum(labels),
                    'E1':sum(edges),'E0':len(edges)-sum(edges)}
    return None

def verify_record(record):
    rows=record['rows']
    n,t=validate(rows)
    for test in record['tests']:
        selected=test['T']
        assert selected is not None
        assert selected.bit_count()==test['r']
        weights=[(row&selected).bit_count() for row in rows]
        ordered=sorted(set(weights))
        assert all(y-x<=1 for x,y in zip(ordered,ordered[1:]))
        states=spectrum(weights)
        for p,values in enumerate(states):
            assert len(values)==max(values)-min(values)+1
            numerator=p*test['r']*t
            assert numerator//n in values and (numerator+n-1)//n in values
            COUNTS['exact_interval_spectra']+=1
    name,p,r,h=row_target(n,t)
    test=next(x for x in record['tests'] if x['r']==r)
    chosen=test['T']
    selected=recover([(row&chosen).bit_count() for row in rows],p,h)
    assert selected is not None
    u,v=2*p-n,2*r-n
    g=2*t*(p+r)-4*h-n*t
    assert (u,v,g) in {'P':[(0,0,0)],'R':[(0,-2,0)],
                         'Q':[(1,-1,1),(1,-1,-1)],'S':[(-1,-1,-2)],'T':[(1,-1,0)]}[name]
    certificates=[]
    for m,k in ((2,2),(1,2),(1,1),(2,1)):
        forbidden=(m%2 and k%2 and t%2 and n%4==2) or (m%2 and n%2 and k%2 and t%4==0)
        if forbidden: continue
        actual_rows=rows
        actual_selected=selected
        actual_chosen=chosen
        if name=='R' and (m,k)==(2,1):
            transposed=[mask(i for i,row in enumerate(rows) if row>>j&1) for j in range(n)]
            trans_T,_=find(transposed,r)
            assert trans_T is not None
            trans_S=recover([(row&trans_T).bit_count() for row in transposed],p,h)
            assert trans_S is not None
            actual_selected,actual_chosen=trans_T,trans_S
        witness=recount(actual_rows,actual_selected,actual_chosen,m,k)
        assert witness is not None,(n,t,name,m,k)
        certificates.append(witness)
        COUNTS['direct_witnesses']+=1
    return {'name':record['name'],'row':name,'witnesses':certificates}

def small_independent():
    # Independent Python row recursion verifies all labeled matrices through n=5.
    result=[]
    for n in range(1,6):
        for t in range(n+1):
            options=[mask(c) for c in combinations(range(n),t)]
            total=0
            def visit(rows,degrees):
                nonlocal total
                if len(rows)==n:
                    total+=1
                    for r in sorted({max(0,n//2-1),n//2}):
                        assert any(gap(rows,mask(c))<=1 for c in combinations(range(n),r))
                    return
                left=n-len(rows)-1
                for row in options:
                    nxt=[x+(row>>j&1) for j,x in enumerate(degrees)]
                    if all(x<=t<=x+left for x in nxt):
                        visit(rows+[row],nxt)
            visit([],[0]*n)
            result.append({'n':n,'t':t,'count':total})
    csv_rows=list(csv.DictReader((ROOT/'exhaustive.csv').open()))
    for item in result:
        if item['n']>1:
            match=next(row for row in csv_rows if int(row['n'])==item['n'] and int(row['t'])==item['t'])
            assert item['count']==int(match['labeled_matrices']) and int(match['failed_sizes'])==0
    return result

def circulant_checks():
    count=0
    # Every difference set, rather than only contiguous or randomly chosen offsets.
    for n in range(1,15):
        for difference_mask in range(1<<n):
            rows=circulant(n,[i for i in range(n) if difference_mask>>i&1])
            t=difference_mask.bit_count()
            for r in {max(0,n//2-1),n//2}:
                chosen=(1<<r)-1
                weights=[(row&chosen).bit_count() for row in rows]
                assert all(abs(weights[i]-weights[(i+1)%n])<=1 for i in range(n))
                assert gap(rows,chosen)<=1
                name,p,target_r,h=row_target(n,t)
                if r==target_r:
                    assert h in spectrum(weights)[p]
            count+=1
    return count

def fano_obstacle():
    rows=projective(2)
    cases=[]
    for choice in combinations(range(7),3):
        selection=mask(choice)
        weights=[(row&selection).bit_count() for row in rows]
        cases.append({'T':selection,'weights':weights,'gap':gap(rows,selection),
                      'range':max(weights)-min(weights),'squares':sum(x*x for x in weights)})
    assert {x['squares'] for x in cases}=={15}
    assert {x['range'] for x in cases}=={2}
    bad=next(x for x in cases if x['gap']==2)
    good=next(x for x in cases if x['gap']==1)
    # This optimizer can even miss the target needed by the reduction.
    row,p,r,h=row_target(7,3)
    assert h not in spectrum(bad['weights'])[p]
    return {'rows':rows,'bad':bad,'good':good,'all_T':cases,'target_h':h,'target_p':p,
            'target_still_attainable_on_bad_T':False}

def main():
    data=json.loads((ROOT/'stress_results.json').read_text(encoding='utf-8'))
    assert not data['failures']
    witnesses=[verify_record(record) for record in data['records']]
    independent=small_independent()
    circulants=circulant_checks()
    obstacle=fano_obstacle()
    result={'status':'PASS','counters':dict(COUNTS),'stress_graphs':len(witnesses),
            'independent_python_labeled_counts':independent,'circulant_difference_sets':circulants,
            'fano_obstacle':obstacle,'witnesses':witnesses}
    (ROOT/'verification.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps({k:v for k,v in result.items() if k not in ('witnesses','fano_obstacle')}))

if __name__=='__main__': main()
