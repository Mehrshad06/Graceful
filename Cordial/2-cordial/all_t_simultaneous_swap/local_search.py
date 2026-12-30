"""Deterministic strict local descent with both single and simultaneous swaps."""
from collections import Counter
from pathlib import Path
import json
import random
import sys

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'general_t_attack'))
from search import circulant, fixtures, mask
from verify import row_target
RNG=random.Random(2026123101)

def neighbors(rows,S,T):
    n=len(rows)
    rb=[(row&T).bit_count() for row in rows]
    sc=[sum(rows[i]>>j&1 for i in range(n) if S>>i&1) for j in range(n)]
    bs=[i for i in range(n) if S>>i&1];bo=[i for i in range(n) if not S>>i&1]
    cs=[j for j in range(n) if T>>j&1];co=[j for j in range(n) if not T>>j&1]
    for b in bs:
        for b0 in bo:yield S^(1<<b)^(1<<b0),T,rb[b0]-rb[b],('B',b,b0)
    for c in cs:
        for c0 in co:yield S,T^(1<<c)^(1<<c0),sc[c0]-sc[c],('C',c,c0)
    for b in bs:
        for b0 in bo:
            for c in cs:
                for c0 in co:
                    correction=((rows[b0]>>c0&1)+(rows[b]>>c&1)
                                -(rows[b0]>>c&1)-(rows[b]>>c0&1))
                    yield S^(1<<b)^(1<<b0),T^(1<<c)^(1<<c0),rb[b0]-rb[b]+sc[c0]-sc[c]+correction,('BC',b,b0,c,c0)

def descend(rows,S,T,hstar):
    h=sum((row&T).bit_count() for i,row in enumerate(rows) if S>>i&1)
    steps=0
    while h!=hstar:
        move=next(((s,t,change) for s,t,change,_ in neighbors(rows,S,T) if abs(h+change-hstar)<abs(h-hstar)),None)
        if move is None:return S,T,h,steps
        S,T,change=move
        h+=change;steps+=1
    return S,T,h,steps

def quick():
    cases=[]
    for name,rows in fixtures():
        n=len(rows);t=rows[0].bit_count()
        if not(6<=n<=18 and t<=n//2):continue
        cases.append((name,rows))
    for n in range(6,19):
        for t in range(1,n//2+1):
            cases.append((f'circulant_{n}_{t}',circulant(n,range(t))))
    traps=[];counts=Counter()
    for name,rows in sorted(cases,key=lambda item:(len(item[1]),item[1][0].bit_count(),item[0])):
        n=len(rows);t=rows[0].bit_count();label,p,r,hstar=row_target(n,t)
        for repeat in range(80):
            S=mask(RNG.sample(range(n),p));T=mask(RNG.sample(range(n),r))
            S,T,h,steps=descend(rows,S,T,hstar)
            counts['starts']+=1;counts['steps']+=steps
            if h!=hstar:
                record={'name':name,'rows':rows,'n':n,'t':t,'row':label,'p':p,'r':r,'hstar':hstar,'S':S,'T':T,'h':h}
                traps.append(record)
                print('TRAP',json.dumps(record),flush=True)
                break
        counts['graphs']+=1
    (ROOT/'quick_results.json').write_text(json.dumps({'counts':dict(counts),'traps':traps},indent=2),encoding='utf-8')
    print(dict(counts),'traps',len(traps),flush=True)

if __name__=='__main__':quick()
