"""Reproduce algebra checks, realizable profile checks, and exact-search oracle tests."""
import itertools,json
from pathlib import Path
from core_completion import canonical,complete,patch
from profile4 import construct_core,balanced_colorings
from exact_ala import decide,verify,graph
from projective13 import graph as build

def realize(n,z):
    q,s=divmod(n,3);H=sum(z);g=q-s-H
    a=[2*z[i]+g+4*int((s==1 and i==0)or(s==2 and i in(1,2))) for i in range(3)]
    profiles=[]
    for i in range(3):
        profiles += [[1+int(j==i) for j in range(3)] for _ in range(a[i])]
        profiles += [[2*int(j!=i) for j in range(3)] for _ in range(z[i])]
    assert len(profiles)==n
    B=[c for c,k in enumerate(canonical(n)) for _ in range(k)];adj=[]
    for c,size in enumerate(canonical(n)):
        deg=[v[c] for v in profiles]
        for _ in range(size):
            row=sorted(range(n),key=lambda j:(-deg[j],j))[:4]
            if len(row)<4 or min(deg[j] for j in row)<1:return None
            adj.append(row)
            for j in row:deg[j]-=1
        assert not any(deg)
    return adj,B

def brute(adj,m,k):
    nbr,n,t=graph(adj,m,k);N=len(nbr);M=sum(map(len,nbr))//2
    for suffix in itertools.product(range(3),repeat=N-1):
        x=(0,)+suffix;V=[x.count(c) for c in range(3)]
        if max(V)-min(V)>1:continue
        E=[0]*3
        for i,row in enumerate(nbr):
            for j in row:
                if i<j:E[(x[i]+x[j])%3]+=1
        if max(E)-min(E)<=1:return True
    return False

def run():
    for tm,r,s,l in itertools.product(range(3),repeat=4):patch(tm,r,s,l)
    count=walks=skipped=0;seen=set();witnesses=[]
    for n in range(4,41):
        q,s=divmod(n,3)
        for H in range(max(0,q-s)+1):
            if q-s-H<H%3:continue
            for z0 in range(H+1):
                for z1 in range(H-z0+1):
                    z=(z0,z1,H-z0-z1);inp=realize(n,z)
                    if inp is None:skipped+=1;continue
                    adj,B=inp;w,meta=construct_core(adj,B);assert w is not None
                    count+=1;seen.add((s,H%3))
                    for m,k in itertools.product([1,2,3,4],repeat=2):
                        result=complete(n,4,w['B'],w['C'],m,k);verify(adj,result);walks+=1
                    if not any(x['n']%3==s and x['H']%3==H%3 for x in witnesses):witnesses.append({'n':n,'H':H,'adjacency':adj,'B':B,'C':w['C']})
    oracle=0
    for n in range(1,4):
        # Independently enumerate all regular binary matrices of these sizes.
        for bits in itertools.product((0,1),repeat=n*n):
            adj=[[j for j in range(n) if bits[i*n+j]] for i in range(n)];t=len(adj[0])
            if not t or any(len(r)!=t for r in adj) or any(sum(j in r for r in adj)!=t for j in range(n)):continue
            for m,k in [(1,1),(1,2)]:
                got=decide(adj,m,k);assert (got['status']=='YES')==brute(adj,m,k);oracle+=1
    # Test UNKNOWN explicitly; it must never be reported as NO.
    assert decide([[0]],1,1,0)['status']=='UNKNOWN'
    assert len(list(balanced_colorings(5)))==30
    pg=build();assert len(pg['adjacency'])==13
    out={'status':'PASS','residue_patches':81,'profile_instances':count,'outer_walks':walks,'nonrealizable_histograms_skipped':skipped,'residue_buffer_pairs':sorted(seen),'exact_oracle_comparisons':oracle,'projective13':'generated and structural assertions passed'}
    here=Path(__file__).parent;(here/'profile_witnesses.json').write_text(json.dumps(witnesses,indent=2));(here/'validation.json').write_text(json.dumps(out,indent=2));print(json.dumps(out))
if __name__=='__main__':run()

