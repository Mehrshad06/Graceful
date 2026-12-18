"""Independent full-graph counts over arbitrary switched regular inputs."""
from pathlib import Path
import random,itertools,json
from universal_outer import construct,sufficient_bound
from exact_ala import verify

def random_core(n,t,rng):
    rows=[set((i+j)%n for j in range(t))for i in range(n)]
    for _ in range(12*n*t):
        i,j=rng.sample(range(n),2)if n>1 else(0,0)
        a=rng.choice(tuple(rows[i]));b=rng.choice(tuple(rows[j]))
        if a!=b and b not in rows[i]and a not in rows[j]:rows[i].remove(a);rows[j].remove(b);rows[i].add(b);rows[j].add(a)
    return [sorted(r)for r in rows]

def run():
    rng=random.Random(20261216);walks=0;graphs=0;coverage=set();samples=[];small=0
    for n in range(1,6):
        for t in range(1,n+1):
            possible=list(itertools.combinations(range(n),t))
            for rows in itertools.product(possible,repeat=n):
                if any(sum(j in r for r in rows)!=t for j in range(n)):continue
                small+=1
                for m,k in [(1,1),(1,2),(1,3),(2,1),(2,2),(2,3),(3,1),(3,2),(3,3)]:assert construct(rows,m,k)['status']=='YES';walks+=1
    for n in range(6,49):
        degrees=range(1,n+1)if n<=24 else sorted({1,2,3,4,5,n//2,n-5,n-4,n-3,n-2,n-1,n})
        for t in degrees:
            adj=random_core(n,t,rng);d=min(t,n-t);bound=sufficient_bound(n,t);graphs+=1
            pairs=list(itertools.product(range(3),repeat=2))if n<=24 else[(0,0),(0,1),(1,2)]
            for r,s in pairs:
                m=bound+r;k=bound+s;out=construct(adj,m,k);assert out['status']=='YES';verify(adj,out['witness']);walks+=1
                coverage.add((n%3,t%3,m%3,k%3,t>n//2))
                if n==11 and t in[4,5,6,7]and r==0 and s==1:samples.append({'input':{'adjacency':adj},'output':out})
    # Larger orders, both sparse and dense, including all size residues.
    for n in [59,60,61,89,90,91,119,120,121]:
        for t in sorted({4,5,n//2,n-5,n-4}):
            adj=random_core(n,t,rng);d=min(t,n-t);bound=sufficient_bound(n,t);out=construct(adj,bound+1,bound+2);assert out['status']=='YES';walks+=1;graphs+=1
    # Outer lifting: colors on B,C remain identical at the same residue pair.
    for n,t in [(11,4),(11,7),(12,5),(13,6)]:
        adj=random_core(n,t,rng);bound=sufficient_bound(n,t)
        x=construct(adj,bound,bound+1);y=construct(adj,bound+6,bound+10)
        assert x['witness']['B']==y['witness']['B']and x['witness']['C']==y['witness']['C']
    out={'status':'PASS','all_labeled_regular_small_cores_n_le_5':small,'arbitrary_regular_test_cores':graphs,'full_outer_walks':walks,'parameter_residue_combinations':len(coverage),'seed':20261216,'n_max':121}
    here=Path(__file__).parent;(here/'universal_validation.json').write_text(json.dumps(out,indent=2));(here/'unrestricted_n11_witnesses.json').write_text(json.dumps(samples,indent=2));print(json.dumps(out))
if __name__=='__main__':run()
