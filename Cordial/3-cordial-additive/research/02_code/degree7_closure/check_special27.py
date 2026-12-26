from itertools import combinations,permutations
from pathlib import Path
import json
R=[3]*6+[5,10]+[12]*4+[20,24,36,40]+[48]*5
BASE=Path(__file__).resolve().parent
if BASE.parent.name=='02_code':BASE=BASE.parents[1]/'03_certificates/degree7_closure'
B=list(map(int,(BASE/'special27_word.txt').read_text().split()[1]))
assert len(R)==len(B)==21 and [B.count(i)for i in range(3)]==[7]*3
H=[[sum(B[i]==c and bool(x>>j&1)for i,x in enumerate(R))for c in range(3)]for j in range(6)]
assert all(sum(v)==7 for v in H)
assert all(x.bit_count()==2 for x in R)
cols=[{i for i,x in enumerate(R)if x>>j&1}for j in range(6)]
loads=[sum(len(c&d)for d in cols)-7 for c in cols]
assert loads==[7]*6
words=set(permutations([0,0,1,1,2,2]))
possible={tuple(sum(h[(i-c)%3]for h,c in zip(H,w))-14 for i in range(3))for w in words}
errors={(i,j,-i-j)for i in range(-7,8)for j in range(-7,8)if i*i+j*j+(i+j)**2<=72 and (j-(-i-j))%3==0}
assert errors<=possible
for zeros in range(3,8):
    edge_sum=2*(7-zeros)
    assert edge_sum-(edge_sum+5)//6<7
def pairings(v):
    if not v:yield []
    for i in range(1,len(v)):
        for rest in pairings(v[1:i]+v[i+1:]):yield [(v[0],v[i])]+rest
def partitions(v):
    if not v:yield []
    else:
        a=v[0]
        for rest in partitions(v[1:]):yield [[a]]+rest
        for i in range(1,len(v)):
            for rest in partitions(v[1:i]+v[i+1:]):yield [[a,v[i]]]+rest
cases=0
for p in partitions(list(range(6))):
    forbidden={tuple(sorted(c))for c in p if len(c)==2}
    assert any(not any(tuple(sorted(e))in forbidden for e in m)for m in pairings(list(range(6))))
    cases+=1
assert cases==76
record=dict(rows=R,B_local=B,profile=H,maximum_error=72,error_class=0,error_states=len(errors),
            zero_rows=6,pairing_partitions=cases,status='PASS',errors=0)

print(json.dumps(record,indent=2))

