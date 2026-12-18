import itertools,json,random
from pathlib import Path
from construct_ala import construct,universal
from exact_ala import verify
def run():
    rng=random.Random(20261215);counts={};universal_count=0
    for n in range(1,41):
        for t in sorted({d for d in [1,2,3,n-3,n-2,n-1,n] if 1<=d<=n}):
            adj=[set((i+a)%n for a in range(t)) for i in range(n)]
            for _ in range(n*10):
                a,b=rng.sample(range(n),2) if n>1 else (0,0)
                if adj[a] and adj[b]:
                    x=rng.choice(sorted(adj[a]));y=rng.choice(sorted(adj[b]))
                    if x!=y and y not in adj[a] and x not in adj[b]:adj[a].remove(x);adj[b].remove(y);adj[a].add(y);adj[b].add(x)
            adj=[sorted(row)for row in adj]
            for m,k in itertools.product([1,2,3,7],repeat=2):
                result=construct(adj,m,k);assert result['status']=='YES';counts[result['method']]=counts.get(result['method'],0)+1
        for t in range(1,n+1):
            adj=[[(i+a)%n for a in range(t)]for i in range(n)];h=max(t,n-t)
            for m,k in itertools.product(range(h,h+4),repeat=2):
                w=universal(adj,m,k)
                if w is not None:verify(adj,w);universal_count+=1
    witnesses=json.loads((Path(__file__).parent/'profile_witnesses.json').read_text())
    for row in witnesses:
        from profile4 import construct_core
        from core_completion import complete
        core,_=construct_core(row['adjacency'],row['B']);verify(row['adjacency'],complete(row['n'],4,core['B'],core['C'],5,8))
    out={'status':'PASS','constructor_walks':counts,'any_degree_outer_walks':universal_count,'conditional_samples':len(witnesses)}
    (Path(__file__).parent/'dispatch_validation.json').write_text(json.dumps(out,indent=2));print(json.dumps(out))
if __name__=='__main__':run()
