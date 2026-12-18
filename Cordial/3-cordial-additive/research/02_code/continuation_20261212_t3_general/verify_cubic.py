"""Independent direct witness checker; no import of the constructor."""
from pathlib import Path
import argparse,json
def verify(adjacency,w):
    n=len(adjacency)
    assert n>=3 and len(w['B'])==n and len(w['C'])==n
    degrees=[0]*n;vc=[];ec=[0,0,0]
    for name in ['B','C']:
        count=[0,0,0]
        for c in w[name]:assert c in (0,1,2);count[c]+=1
        assert max(count)-min(count)<=1
        vc.append(count)
    for i,row in enumerate(adjacency):
        assert len(row)==3 and len(set(row))==3
        for j in row:
            assert isinstance(j,int) and 0<=j<n
            degrees[j]+=1;ec[(w['B'][i]+w['C'][j])%3]+=1
    assert degrees==[3]*n and ec==[n,n,n]
    return {'status':'PASS','n':n,'B_counts':vc[0],'C_counts':vc[1],'edge_counts':ec}
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('graph');p.add_argument('witness');p.add_argument('output');a=p.parse_args()
    g=json.loads(Path(a.graph).read_text());w=json.loads(Path(a.witness).read_text())
    adj=g.get('adjacency')
    if adj is None:adj=[[j for j,x in enumerate(row)if x=='1']for row in g['rows']]
    result=verify(adj,w);Path(a.output).write_text(json.dumps(result,indent=2));print(json.dumps(result))
