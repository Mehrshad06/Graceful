"""Complete four-layer figures for all examples in the Persian handout."""

from pathlib import Path
import json
import numpy as np

from kaheni_blowup import construct as blowup
from kaheni_odd_blocks import construct as odd_blocks
from kaheni_paired_outer import construct as paired
from circulant_6_3_even_outer import construct as circ
from circulant_6_3_fixed_outer import construct as fixed
from circulant_8_4_outer import construct as circ8
from noncirculant_8_4_outer import construct as alternative
from draw_circulant_8_4_example import draw_graph

ROOT=Path(__file__).parent
OUTPUT=ROOT/'presentation_graphs'


def block_edges(r,t):
    return [(t*i+j,t*i+rho) for i in range(r) for j in range(t) for rho in range(t)]


def worked_examples():
    small,small_edges=circ(3,2)
    cover,cover_edges=circ(3,2,3)
    alt,alt_edges=alternative(4,1)
    return [
        (blowup(2,2,2,1),block_edges(2,2),('B0','C0'),'Two complete bipartite components'),
        (odd_blocks(2,3,2,1),block_edges(3,2),('B1','C1'),'Three complete bipartite components'),
        (paired(2,2,2,2),block_edges(2,2),('B2','C3'),'Two components with paired outer labels'),
        (small,small_edges,('B2','C3'),'The degree-three circulant core'),
        (cover,cover_edges,('B0','C1'),'A connected three-fold cover'),
        (fixed(2,1),small_edges,('B0','C0'),'A seed with one outer vertex'),
        (circ8(4,1),[(i,(i+j)%8) for i in range(8) for j in range(4)],('B2','C4'),'The degree-four circulant core'),
        (alt,alt_edges,('B1','C7'),'A second connected degree-four core'),
    ]


def draw_examples():
    OUTPUT.mkdir(exist_ok=True)
    records=[]
    for number,(layers,edges,focus,description) in enumerate(worked_examples(),1):
        m,n,cn,k=map(len,layers)
        assert cn==n and len(edges)%n==0
        t=len(edges)//n
        assert all(sum(i==s for i,j in edges)==t and sum(j==s for i,j in edges)==t for s in range(n))
        values={f'{layer}{i}':v for layer,row in zip('ABCD',layers) for i,v in enumerate(row)}
        pairs=([(f'A{i}',f'B{j}','AB') for i in range(m) for j in range(n)]
                +[(f'B{i}',f'C{j}','BC') for i,j in edges]
                +[(f'C{i}',f'D{j}','CD') for i in range(n) for j in range(k)])
        weighted=[(u,v,group,abs(values[u]-values[v])) for u,v,group in pairs]
        assert len(weighted)==n*(m+k+t) and min(values.values())==0 and max(values.values())==len(weighted)
        assert focus in [(u,v) for u,v,_,_ in weighted]
        height=max(817,324+70*(n-1))
        middle=(height-203+122)/2
        coords={}
        for layer,x,row in zip('ABCD',(101,394,858,1135),layers):
            length=len(row)
            order=list(range(length))
            if layer=='C' and number==7:order=order[1:]+order[:1]
            offset=(height-325)*(0.5 if layer in 'BC' else 0.32)
            ys=np.linspace(middle+offset,middle-offset,length) if length>1 else [middle]
            coords.update({f'{layer}{i}':np.array([x,y]) for i,y in zip(order,ys)})
        file=OUTPUT/f'example_{number:02}'
        draw_graph(values,weighted,coords,height,f'Theorem {number} · {description}',
                   f'n = {n}   ·   t = {t}   ·   m = {m}   ·   k = {k}',focus,
                   file.with_suffix('.png'),file.with_suffix('.pdf'))
        records.append(dict(theorem=number,n=n,t=t,m=m,k=k,vertices=len(values),edges=len(weighted),
                            highlighted_edge=list(focus),difference=abs(values[focus[0]]-values[focus[1]])))
        print(f'Example {number}: {len(values)} vertices and {len(weighted)} edge labels',flush=True)
    (ROOT/'results'/'kaheni_illustrated_examples.json').write_text(json.dumps(records,indent=2),encoding='utf-8')


if __name__=='__main__':
    draw_examples()
