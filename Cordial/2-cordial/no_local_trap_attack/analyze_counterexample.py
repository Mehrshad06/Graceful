"""Independent direct-edge certificate of the SAT trap and escape moves."""
from collections import Counter
from itertools import combinations
from pathlib import Path
import json
import sys

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'all_t_simultaneous_swap'))
from local_search import neighbors
sys.path.insert(0,str(ROOT.parent/'general_t_attack'))
from verify import recount

def hcount(rows,S,T):return sum((row&T).bit_count() for i,row in enumerate(rows) if S>>i&1)
def phi(rows,T):return sum((row&T).bit_count()**2 for row in rows)

def check(record):
    n,t=record['n'],record['t'];p,r=record['p'],record['r']
    rows=record['rows'];S=(1<<p)-1;T=(1<<r)-1
    target=record['hstar'];h=hcount(rows,S,T);d=abs(h-target)
    assert h==record['h'] and d==record['d']
    assert all(row.bit_count()==t for row in rows)
    assert all(sum(row>>j&1 for row in rows)==t for j in range(n))
    hist={kind:Counter() for kind in ('B','C','BC')}
    neutral=[]
    for nextS,nextT,delta,move in neighbors(rows,S,T):
        direct=hcount(rows,nextS,nextT)
        assert direct-h==delta
        assert abs(direct-target)>=d
        hist[move[0]][delta]+=1
        if direct==h:neutral.append((nextS,nextT,move))
    def best_single_side_two_swaps(side):
        start=S if side=='B' else T
        inside=[i for i in range(n) if start>>i&1]
        outside=[i for i in range(n) if not start>>i&1]
        histogram=Counter()
        for removed in combinations(inside,2):
            for added in combinations(outside,2):
                result=start
                for i in removed+added:result^=1<<i
                direct=hcount(rows,result,T) if side=='B' else hcount(rows,S,result)
                histogram[direct-h]+=1
        return histogram
    two_B=best_single_side_two_swaps('B');two_C=best_single_side_two_swaps('C')
    assert not any(abs(h+delta-target)<d for delta in two_B)
    assert not any(abs(h+delta-target)<d for delta in two_C)
    escape=None;lower_phi=None
    for nextS,nextT,move in neutral:
        if phi(rows,nextT)<phi(rows,T) and lower_phi is None:
            lower_phi={'S':nextS,'T':nextT,'move':move,'h':h,'phi':phi(rows,nextT)}
        for finalS,finalT,delta,next_move in neighbors(rows,nextS,nextT):
            if h+delta==target:
                escape={'first':{'S':nextS,'T':nextT,'move':move,'h':h,'phi':phi(rows,nextT)},
                        'second':{'S':finalS,'T':finalT,'move':next_move,'h':target,'phi':phi(rows,finalT)}}
                break
        if escape is not None and lower_phi is not None:break
    assert escape is not None
    finalS,finalT=escape['second']['S'],escape['second']['T']
    witnesses=[]
    for m,k in ((2,2),(1,2),(1,1),(2,1)):
        witness=recount(rows,finalS,finalT,m,k)
        assert witness is not None
        witnesses.append(witness)
    rb=[(row&T).bit_count() for row in rows]
    sc=[sum(row>>j&1 for i,row in enumerate(rows) if S>>i&1) for j in range(n)]
    return {'status':'PASS','n':n,'t':t,'p':p,'r':r,'S':S,'T':T,'h':h,'hstar':target,'d':d,
            'rows':rows,'matrix':[[row>>j&1 for j in range(n)] for row in rows],
            'row_counts':rb,'column_counts':sc,'phi_initial':phi(rows,T),
            'move_delta_histograms':{kind:dict(sorted(values.items())) for kind,values in hist.items()},
            'neighbors_checked':sum(sum(histogram.values()) for histogram in hist.values()),
            'two_swap_B_delta_histogram':dict(sorted(two_B.items())),
            'two_swap_C_delta_histogram':dict(sorted(two_C.items())),
            'lower_phi_neutral_move':lower_phi,'two_step_escape':escape,'cordial_witnesses':witnesses}

def main():
    sources=['cp_deep_14_6.json','cp_profiles_14_6.json','cp_final_d1.json']
    records=[]
    for name in sources:
        data=json.loads((ROOT/name).read_text(encoding='utf-8'))
        for record in data['records']:
            if record['meaning']=='SAT':records.append(check(record))
    assert len(records)==4
    # Relabel the two five-by-five permutation blocks to get a readable canonical witness.
    canonical=[]
    X=list(range(2));Y=list(range(2,7));Z=list(range(7,12));W=list(range(12,14))
    for i in range(14):
        if i in X:cols=Z+[W[i]]
        elif i in Y:cols=[j for j in Y if j!=i]+W
        elif i in Z:cols=X+[j for j in Z if j!=i]
        else:cols=[X[i-12]]+Y
        canonical.append(sum(1<<j for j in cols))
    canonical_record={'n':14,'t':6,'p':7,'r':7,'rows':canonical,'hstar':21,'h':20,'d':1}
    canonical_certificate=check(canonical_record)
    # Simply adding balanced complete components need not preserve a local trap.
    extensions=[]
    for copies in range(1,5):
        rows=canonical[:];S=T=127
        for _ in range(copies):
            offset=len(rows);block=((1<<6)-1)<<offset
            rows.extend([block]*6);S|=7<<offset;T|=7<<offset
        n=len(rows);h=hcount(rows,S,T);target=n*6//4
        move=next((x for x in neighbors(rows,S,T) if h+x[2]==target),None)
        assert move is not None
        extensions.append({'n':n,'h':h,'hstar':target,'improving_move':move[3]})
    output={'status':'PASS','counterexamples':records,'canonical':canonical_certificate,
            'disjoint_balanced_extensions_not_traps':extensions}
    (ROOT/'counterexample_certificates.json').write_text(json.dumps(output,indent=2),encoding='utf-8')
    for record in records:
        print(json.dumps({key:record[key] for key in ('n','t','h','hstar','neighbors_checked','row_counts','column_counts','phi_initial','lower_phi_neutral_move','two_step_escape')}))

if __name__=='__main__':main()
