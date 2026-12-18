"""Independent integer audit of every fixed gadget and packing-table identity."""
from pathlib import Path
import argparse,json
p=argparse.ArgumentParser();p.add_argument('--output',required=True);a=p.parse_args()
P=((1,-1,0),(0,1,-1),(-1,0,1));checks=0
def audit(types,colors,expected_counts):
    global checks
    out=[0,0,0];cnt=[0,0,0]
    for t,c in zip(types,colors):
        cnt[c]+=1
        if t:
            sg,i=t
            for r,x in enumerate(P[i]):out[(r+c)%3]+=sg*x
    assert out==[0,0,0] and cnt==expected_counts,(types,colors,out,cnt)
    checks+=1
for i in range(3):
    for c in range(3):audit([(1,i),(-1,i)],[c,c],[2 if j==c else 0 for j in range(3)])
for sg in [1,-1]:audit([(sg,i)for i in range(3)],[0,1,2],[1,1,1])
for types,colors,cnt in [([(1,0),(-1,2)],[0,1],[1,1,0]),([(-1,0),(1,2)],[0,1],[1,1,0]),([(1,0),(1,0),(1,1)],[0,2,0],[2,0,1]),([(-1,0),(-1,0),(-1,1)],[0,2,0],[2,0,1]),([(-1,1),(-1,2),(-1,2)],[0,0,1],[2,1,0]),([(1,1),(1,2),(1,2)],[0,0,1],[2,1,0])]:audit(types,colors,cnt)
for i in range(3):
    for sg in [1,-1]:
        types=[(1,i),(-1,i),(sg,i),(sg,(i+1)%3),(sg,(i+2)%3),None]
        colors=[0,1,2,0,2,1] if sg==1 else [1,0,2,0,2,1]
        audit(types,colors,[2,2,2])
for i in range(3):
    for j in range(3):
        if i==j:continue
        d=(j-i)%3;audit([(1,i),(-1,i),(1,j),(-1,j),None],[0,d,0,(-d)%3,0],[3,1,1])
# u is arbitrary; each formula is affine with coefficient 1 in every entry.
# Checking parity, minimum u and both parities explicitly validates the identity
# pattern; the report's argument supplies the universal algebraic proof.
packing=0
for u in range(0,201):
    entries=[]
    if u>=1:
        entries.extend([(1,(1,1,0),(u,u-1,u) if u%2==0 else (u-1,u-1,u+1)),(1,(2,0,1),(u-2,u,u) if u%2==0 else (u-1,u,u-1)),(1,(2,1,0),(u-2,u,u) if u%2==0 else (u-1,u-1,u)),(2,(2,0,1),(u-1,u,u) if u%2==0 else (u-1,u+1,u-1)),(2,(2,1,0),(u-1,u,u) if u%2==0 else (u-1,u-1,u+1))])
    entries.append((2,(1,1,0),(u,u,u) if u%2==0 else (u-1,u,u+1)))
    for s,S,R in entries:
        final=tuple(R[i]+S[i]for i in range(3))
        assert min(R)>=0 and sum(final)==3*u+s and max(final)-min(final)<=1
        odd=sum(x%2 for x in R)
        assert odd==(sum(R)%2),R
        packing+=1
result={'status':'PASS','zero_sum_gadget_identities':checks,'packing_table_instances':packing,'all_n_argument':'affine formulas and parity proof in PROOF_t3_all_n_fa.md'}
Path(a.output).write_text(json.dumps(result,indent=2));print(json.dumps(result))
