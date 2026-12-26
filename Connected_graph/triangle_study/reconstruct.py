"""Reconstruct the exact graph represented by a closure failure."""
import json
from pathlib import Path
ROOT=Path(__file__).resolve().parent

def reconstruct(expressions, index):
    operation,left,right=expressions[index]
    if operation<0:
        return dict(n=1,edges=[],root=0)
    a=reconstruct(expressions,left)
    b=reconstruct(expressions,right)
    if operation==0:
        offset=a['n']-1
        mapping={i:(a['root'] if i==b['root'] else offset+1+i-(i>b['root'])) for i in range(b['n'])}
        n=a['n']+b['n']-1
        root=a['root']
        extra=[]
    else:
        mapping={i:a['n']+i for i in range(b['n'])}
        n=a['n']+b['n']
        root=a['root']
        if operation==1:
            extra=[(root,mapping[b['root']])]
        elif operation==2:
            root=n
            n+=1
            extra=[(root,a['root']),(root,mapping[b['root']]),(a['root'],mapping[b['root']])]
        else:
            raise ValueError(operation)
    edges=a['edges']+[(mapping[u],mapping[v]) for u,v in b['edges']]+extra
    return dict(n=n,edges=edges,root=root)

if __name__=='__main__':
    data=json.loads((ROOT/'failure.json').read_text())
    graph=reconstruct(data['expressions'],data['final'])
    if sorted({v for edge in graph['edges'] for v in edge})!=list(range(graph['n'])):
        raise ValueError('Invalid reconstructed vertex set')
    (ROOT/'failure_graph.json').write_text(json.dumps(graph),encoding='utf8')
    print('Reconstructed',graph['n'],'vertices and',len(graph['edges']),'edges')
