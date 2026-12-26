from general import *
from random import Random
rng=Random(452)
total=0
for d in range(7,61):
    a=weights(d)
    assert sum(a)==d and len(a)<=(d.bit_length()+1)
    for i in range(-d,d+1):
        for j in range(max(-d,-d-i),min(d,d-i)+1):
            x=[i,j,-i-j]
            z=moves(x,a)
            assert [sum(w*b[k] for w,b in zip(a,z))for k in range(3)]==x
            total+=1
print('Exact digit vectors',total)
for d in (7,8,11):
    for h in range(3):
        n=18*d*len(weights(d))+h
        adj=[set((i+j)%n for j in range(d)) for i in range(n)]
        for _ in range(5*n):
            i,j=rng.sample(range(n),2)
            x=rng.choice(sorted(adj[i]));y=rng.choice(sorted(adj[j]))
            if x not in adj[j] and y not in adj[i]:
                adj[i]^={x,y};adj[j]^={x,y}
        for flip in (False,True):
            g=[sorted(set(range(n))-r if flip else r) for r in adj]
            ans=solve(g,h+1,5-h)
            assert ans['status']=='YES'
            print(n,len(g[0]),ans['weights'],ans['correction'],ans['verification']['status'])
