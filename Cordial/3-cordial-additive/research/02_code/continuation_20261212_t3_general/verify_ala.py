"""Independent full Ala verifier; explicitly walks all induced edges."""
import argparse,json
from pathlib import Path
def verify(adjacency,w):
    n=len(adjacency);m=w['m'];k=w['k'];degree=[0]*n
    assert n>=3 and m>=1 and k>=1 and [len(w[x])for x in ['A','B','C','D']]==[m,n,n,k]
    V=[0,0,0];E=[0,0,0]
    for layer in ['A','B','C','D']:
        for x in w[layer]:assert x in [0,1,2];V[x]+=1
    for i,row in enumerate(adjacency):
        assert len(row)==3 and len(set(row))==3
        for j in row:
            assert 0<=j<n;degree[j]+=1;E[(w['B'][i]+w['C'][j])%3]+=1
    assert degree==[3]*n
    for a in w['A']:
        for b in w['B']:E[(a+b)%3]+=1
    for c in w['C']:
        for d in w['D']:E[(c+d)%3]+=1
    assert max(V)-min(V)<=1 and max(E)-min(E)<=1
    assert sum(V)==m+2*n+k and sum(E)==n*(m+k+3)
    return {'status':'PASS','vertex_counts':V,'edge_counts':E,'all_core_and_outer_edges_walked':True}
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('graph');p.add_argument('labels');p.add_argument('output');a=p.parse_args()
    g=json.loads(Path(a.graph).read_text());w=json.loads(Path(a.labels).read_text());adj=g.get('adjacency')
    if adj is None:adj=[[j for j,x in enumerate(row)if x=='1']for row in g['rows']]
    r=verify(adj,w);Path(a.output).write_text(json.dumps(r,indent=2));print(json.dumps(r))
