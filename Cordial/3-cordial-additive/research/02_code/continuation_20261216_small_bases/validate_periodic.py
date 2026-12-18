from pathlib import Path
import json,itertools
from collections import Counter
from quartic_family import family,phased,closed_counts,edge_counts,construct,compose

def run():
    here=Path(__file__).parent;table=json.loads((here/'periodic_phases.json').read_text());phase_checks=walks=profile_checks=0;samples=[]
    for q in range(2,9):
        inp=family(q)
        for phase in itertools.product(range(3),repeat=6):
            B,C=phased(inp,phase);assert edge_counts(inp['adjacency'],B,C)==closed_counts(q,phase)
            assert [closed_counts(q+3,phase)[i]-closed_counts(q,phase)[i]for i in range(3)]==[12]*3;phase_checks+=1
    for q in range(2,41):
        inp=family(q);h=[[0]*3 for _ in range(inp['n'])]
        for b,r in enumerate(inp['adjacency']):
            for c in r:h[c][inp['bad_B'][b]]+=1
        assert Counter(map(tuple,h))==Counter({(0,2,2):q-1,(2,0,2):q+1,(2,2,0):q+1});profile_checks+=1
        for complement in[False,True]:
            for m,k in itertools.product(range(1,4),repeat=2):assert construct(q,m,k,complement)['status']=='YES';walks+=1
        if q in[2,4]:samples.append({'input':inp,'output':construct(q,1,1)})
    # The parity/moment contradiction is independent of q, hence only nine rows.
    parity=[]
    for a,d in itertools.product(range(3),repeat=2):
        j=(-(a+d))%3;lhs=[(int(i==0)+int(i==(a-d)%3)+int(i==a)+int(i==d))%2 for i in range(3)];rhs=[(1+int(i==j))%2 for i in range(3)]
        assert lhs!=rhs;parity.append({'a':a,'d':d,'required_j':j,'lhs':lhs,'rhs':rhs})
    for q in[100,333,1000]:assert construct(q,2,3)['status']=='YES';walks+=1
    for q in[10**9,10**9+1,10**9+2]:
        row=next(r for r in table if r['q_mod3']==q%3);assert closed_counts(q,row['phases'])==[4*q+2,4*q+1,4*q+1]
    for qs in[[2],[2,3],[2,3,4],[7,2,5,3],[2,2,2,2,2]]:
        for m,k in[(1,1),(2,3),(4,7)]:assert compose(qs,m,k)['output']['status']=='YES';walks+=1
    out={'status':'PASS','edge_formula_and_increment_checks':phase_checks,'bad_B_profile_inputs':profile_checks,'symbolic_parity_rows':9,'complete_outer_walks':walks,'closed_formula_q_max':10**9+2,'note':'large q uses exact formulas; infinite proof is the symbolic increment, not finite extrapolation'}
    (here/'periodic_validation.json').write_text(json.dumps(out,indent=2));(here/'parity_obstruction_rows.json').write_text(json.dumps(parity,indent=2));(here/'periodic_samples.json').write_text(json.dumps(samples,indent=2));print(json.dumps(out))
if __name__=='__main__':run()
