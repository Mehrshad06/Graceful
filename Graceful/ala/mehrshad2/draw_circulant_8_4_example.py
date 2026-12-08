"""Draw the complete graceful example from the presentation, with all weights."""

from collections import Counter
from pathlib import Path
from random import Random

import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import Circle
import numpy as np

from circulant_8_4_outer import construct
from divisibility_T import verify


ROOT = Path(__file__).parent
PALETTE = {'AB': '#22736b', 'BC': '#365897', 'CD': '#a05a20'}
INK = '#18243b'


def graph_data():
    layers = construct(4, 1)
    verify(4, 8, 4, 1, layers)
    values = {f'{layer}{i}': value for layer, row in zip('ABCD', layers)
              for i, value in enumerate(row)}
    ab = [(f'A{i}', f'B{j}', 'AB') for i in range(4) for j in range(8)]
    bc = [(f'B{i}', f'C{(i+j)%8}', 'BC') for i in range(8) for j in range(4)]
    cd = [(f'C{i}', 'D0', 'CD') for i in range(8)]
    edges = [(u, v, group, abs(values[u]-values[v])) for u, v, group in ab+bc+cd]
    assert sorted(weight for _, _, _, weight in edges) == list(range(1, 73))
    assert Counter(group for _, _, group, _ in edges) == {'AB': 32, 'BC': 32, 'CD': 8}
    return values, edges


def layout():
    columns = [(101, 'A', range(4), np.linspace(526, 210, 4)),
               (394, 'B', range(8), np.linspace(614, 122, 8)),
               (858, 'C', [1,2,3,4,5,6,7,0], np.linspace(614, 122, 8)),
               (1135, 'D', range(1), [368])]
    return {f'{layer}{i}': np.array([x,y]) for x, layer, order, ys in columns
            for i,y in zip(order,ys)}


def label_positions(edges, coords, size):
    """Place each label on its own segment while avoiding other labels."""
    starts = np.array([coords[u] for u, v, _, _ in edges])
    ends = np.array([coords[v] for u, v, _, _ in edges])
    delta = ends-starts
    length2 = (delta**2).sum(axis=1)
    fractions = np.linspace(.20,.80,81)
    choices = starts[:,None,:]+fractions[None,:,None]*delta[:,None,:]
    ridge = (choices[:,:,None,:]-starts[None,None,:,:])
    projection = np.clip((ridge*delta).sum(axis=3)/length2,0,1)
    distances = np.linalg.norm(ridge-projection[:,:,:,None]*delta,axis=3)
    for i in range(len(edges)):
        distances[i,:,i] = np.inf
    local_cost = 4*(np.maximum(0,10-distances)/10)**2
    local_cost = local_cost.sum(axis=2)+2*abs(fractions-.5)
    half_size = np.array([[size if w >= 10 else .72*size,9] for _,_,_,w in edges])
    rng = Random(496)
    best = None
    for trial in range(64):
        order=list(range(len(edges)))
        rng.shuffle(order)
        selected=[]
        indices=[]
        weights=[]
        for i in order:
            cost=local_cost[i].copy()
            if selected:
                gaps=np.abs(choices[i,:,None,:]-np.array(selected))
                required=half_size[i]+half_size[indices]+3
                overlaps=np.all(gaps<required,axis=2)
                cost+=100*overlaps.sum(axis=1)
            pick=int(cost.argmin())
            selected.append(choices[i,pick]);indices.append(i);weights.append(cost[pick])
        total=sum(weights)
        if best is None or total<best[0]:
            best=total, np.array(selected)[np.argsort(indices)]
    positions=best[1]
    for i in range(len(edges)):
        assert not np.any(np.all(np.abs(positions[i]-positions[:i]) < half_size[i]+half_size[:i],axis=1))
    return positions


def draw():
    values,edges=graph_data()
    draw_graph(values,edges,layout(),817,'Graceful labeling of the Ala graph',
               'n = 8   ·   t = 4   ·   m = 4   ·   k = 1',('B2','C4'),
               ROOT/'presentations/circ_8_4_labeled_graph.png',ROOT/'results'/'circ_8_4_labeled_graph_vector.pdf')


def draw_graph(values,edges,coords,height,title,subtitle,focus,png,pdf):
    assert len(values)==len(set(values.values()))
    assert len(edges)==len({(u,v) for u,v,_,_ in edges})
    assert sorted(w for _,_,_,w in edges)==list(range(1,len(edges)+1))
    assert all(w==abs(values[u]-values[v]) for u,v,_,w in edges)
    positions={}
    for group in PALETTE:
        group_edges=[row for row in edges if row[2]==group]
        points=label_positions(group_edges,coords,size=16 if len(edges)>99 else 13)
        positions.update({(u,v):point for (u,v,_,_),point in zip(group_edges,points)})
    fig,ax=plt.subplots(figsize=(16,16*height/1234))
    fig.subplots_adjust(0,0,1,1)
    ax.set(xlim=(0,1234),ylim=(0,height),aspect='equal')
    ax.axis('off')
    ax.text(55,height-55,title,color=INK,fontsize=25,weight='bold',va='center')
    ax.text(56,height-89,subtitle,color='#4e5e77',fontsize=12,va='center')
    ax.text(1177,height-84,f'{len(values)} vertices  /  {len(edges)} edges',color=INK,fontsize=13,ha='right',va='center')
    ax.plot([54,1179],[height-115,height-115],color='#d8e1eb',lw=1)
    for layer in 'ABCD':
        x=coords[f'{layer}0'][0]
        num=sum(name.startswith(layer) for name in values)
        ax.text(x,height-153,f'Layer {layer}  /  {num}',ha='center',va='center',fontsize=12,weight='bold',color=INK)

    for u,v,group,_ in edges:
        start,end=coords[u],coords[v]
        color=PALETTE[group]
        marked=(u,v)==focus
        ax.plot([start[0],end[0]],[start[1],end[1]],color='#b74439' if marked else color,
                lw=1.75 if marked else .82,alpha=.89 if marked else .43,zorder=3 if marked else 2)
    for u,v,group,weight in edges:
        x,y=positions[(u,v)]
        marked=(u,v)==focus
        color='#a82e24' if marked else PALETTE[group]
        ax.text(x,y,str(weight),ha='center',va='center',fontsize=9.4,weight='bold',color=color,
                bbox=dict(boxstyle='round,pad=.20',fc='#fff5f1' if marked else 'white',
                          ec=color if marked else 'none',lw=.8),zorder=6 if marked else 5)
    for name,value in values.items():
        x,y=coords[name]
        marked=name in focus
        ax.add_patch(Circle((x,y),22,fc='#fff1ed' if marked else '#eaf2fa',
                            ec='#b74439' if marked else '#8ca7c4',lw=1.3,zorder=7))
        ax.text(x,y+7,name,ha='center',va='center',fontsize=8.5,color='#445773',zorder=8)
        ax.text(x,y-7,str(value),ha='center',va='center',fontsize=12.5,weight='bold',color=INK,zorder=8)
    ax.plot([54,1179],[75,75],color='#d8e1eb',lw=1)
    for x,group in zip((60,225,385),PALETTE):
        weights=sorted(w for _,_,kind,w in edges if kind==group)
        legend=(f'{weights[0]}–{weights[-1]}' if weights==list(range(weights[0],weights[-1]+1))
                else f'{len(weights)} edges')
        ax.plot([x,x+19],[47,47],lw=2.2,color=PALETTE[group])
        ax.text(x+26,47,f'{group}  {legend}',va='center',fontsize=10,color=INK)
    u,v=focus
    x,y=sorted((values[u],values[v]),reverse=True)
    ax.text(1177,47,f'Highlighted edge:  {u} — {v}     |{x} − {y}| = {x-y}',ha='right',va='center',fontsize=11,color='#912e26')
    fig.savefig(png,dpi=230,facecolor='white')
    fig.savefig(pdf,facecolor='white')
    plt.close(fig)


if __name__=='__main__':
    draw()
