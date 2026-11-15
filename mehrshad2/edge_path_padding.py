"""Restricted normalized-R insertion: replace one edge by a 9-edge path.
Adds four B vertices and two C vertices of each color. Searches witnesses,
never treats failure of this particular insertion model as a graph result.
"""
from pathlib import Path
from collections import defaultdict
import json,time,sys
from itertools import combinations_with_replacement
from trade_formulas import construct
ROOT=Path(__file__).resolve().parent

def seed_from_certificate(cert):
    A,B,C,D=construct(1,1,cert);r=len(B)//2;K=(3*r+1)//2
    cs=[(0,c-r-K) if c<4*r else (1,c-(11*r+1)//2) for c in C]
    es=[];off=0
    for size in cert['parts']:
        for i in range(size):es.extend([(off+i,off+i),(off+i,off+(i+1)%size)])
        off+=size
    assert all(sorted(K+cs[c][1]-B[b] for b,c in es if cs[c][0]==color)==list(range(1,2*r+1)) for color in [0,1])
    return dict(B=B,C=cs,edges=es,parts=cert['parts'])

def search(seed,seconds=3,component=None,split=False):
    B=seed['B'];C=seed['C'];es=seed['edges'];n=len(B);r=n//2;K=(3*r+1)//2+3;target=set(range(1,n+5));start=time.monotonic();cut_checks=0;paths=0
    startpart=[]
    for j,size in enumerate(seed['parts']):startpart.extend([j]*size)
    def path(bs,cs,oldb,oldc,missing,bpool,cpool):
        # DFS order C,B,C,B,...,C,B,old-C. All signed differences positive.
        nonlocal paths
        picked=[]
        def walk(b,bb,cc):
            if not cc:
                color,u=oldc;v=K+u-b
                if v in missing[color]:
                    return list(picked)
                return None
            for ci in cc:
                color,u=cpool[ci];v=K+u-b
                if v not in missing[color]:continue
                missing[color].remove(v)
                for bi in bb:
                    w=K+u-bpool[bi]
                    if w not in missing[color]:continue
                    missing[color].remove(w);picked.append((ci,bi))
                    ans=walk(bpool[bi],[x for x in bb if x!=bi],[x for x in cc if x!=ci])
                    picked.pop();missing[color].add(w)
                    if ans is not None:missing[color].add(v);return ans
                missing[color].add(v)
            return None
        return walk(oldb,list(range(4)),list(range(4)))
    bcuts=list(combinations_with_replacement(range(n+1),2)) if split else [(b,b) for b in range(n+1)]
    ccuts=list(combinations_with_replacement(range(r+1),2)) if split else [(c,c) for c in range(r+1)]
    for cutb in bcuts:
        bs=[b+2*(b>=cutb[0])+2*(b>=cutb[1]) for b in B]
        for cut0 in ccuts:
            for cut1 in ccuts:
                cut_checks+=1
                if time.monotonic()-start>seconds:return dict(status='UNKNOWN_TEMPLATE',cut_checks=cut_checks,seconds=time.monotonic()-start)
                cuts=[cut0,cut1];cs=[(col,u+(u>=cuts[col][0])+(u>=cuts[col][1])) for col,u in C]
                buckets=[defaultdict(list),defaultdict(list)];conflicts=[]
                for ei,(b,c) in enumerate(es):
                    color,u=cs[c];v=K+u-bs[b]
                    if v not in target:conflicts.append({ei})
                    buckets[color][v].append(ei)
                for dd in buckets:
                    for vals in dd.values():
                        if len(vals)>2:conflicts.append(set())
                        elif len(vals)==2:conflicts.append(set(vals))
                removable=set.intersection(*conflicts) if conflicts else set(range(len(es)))
                for ei in sorted(removable):
                    b,c=es[ei]
                    if component is not None and startpart[b]!=component:continue
                    missing=[target-set(K+cs[v][1]-bs[u] for jj,(u,v) in enumerate(es) if jj!=ei and cs[v][0]==color) for color in [0,1]]
                    cp=[(0,cut0[0]),(0,cut0[1]+1),(1,cut1[0]),(1,cut1[1]+1)];bp=[cutb[0],cutb[0]+1,cutb[1]+2,cutb[1]+3]
                    ans=path(bs,cs,bs[b],cs[c],missing,bp,cp)
                    if ans is None:continue
                    newes=[e for j,e in enumerate(es) if j!=ei];prev=b
                    for ci,bi in ans:
                        newes.extend([(prev,n+ci),(n+bi,n+ci)]);prev=n+bi
                    newes.append((prev,c));parts=list(seed['parts']);parts[startpart[b]]+=4
                    out=dict(B=bs+bp,C=cs+cp,edges=newes,parts=parts)
                    for color in [0,1]:assert sorted(K+out['C'][v][1]-out['B'][u] for u,v in newes if out['C'][v][0]==color)==list(range(1,n+5))
                    return dict(status='FOUND',cut_checks=cut_checks,seconds=time.monotonic()-start,cutB=cutb,cutC=cuts,removed_edge=ei,path=ans,seed=out)
    return dict(status='EXHAUSTED_TEMPLATE',cut_checks=cut_checks,seconds=time.monotonic()-start)

if __name__=='__main__':
    split='--split' in sys.argv
    certs=json.loads((ROOT/'results'/'R_trade_formula_certificates.json').read_text());rows=[]
    for cert in certs:
        if cert['n']>10:continue
        for component in range(len(cert['parts'])):
            row=search(seed_from_certificate(cert),2,component,split);row.update(n=cert['n'],parts=cert['parts'],component=component);rows.append(row)
            print({key:val for key,val in row.items() if key!='seed'},flush=True)
    (ROOT/'results'/('edge_path_padding_split.json' if split else 'edge_path_padding.json')).write_text(json.dumps(rows,indent=2),encoding='utf-8')
