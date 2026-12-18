import itertools,json,random
from pathlib import Path
from general_profiles import profile_core
from core_completion import canonical,complete
from exact_ala import verify
from orbit_lift import construct as orbit
from block_partition import construct as blocks
from construct_general import construct as dispatch
from make_small_table import enumerate_table

def realize(n,t,special):
    h,d=divmod(t,3);nn,s=divmod(n,3);H=sum(special)
    if d==1:
        g=nn-h*s-H;z=special;a=[2*z[i]+g+t*int((s==1 and i==0)or(s==2 and i in(1,2)))for i in range(3)]
    else:
        g=nn-(0 if s==0 else 2*h+1 if s==1 else h)-H;a=special;z=[2*a[i]+g+t*int((s==1 and i in(1,2))or(s==2 and i==0))for i in range(3)]
    if g<H%3 or min(list(a)+list(z))<0:return None
    P=[[h+d*int(j==i)for j in range(3)]for i in range(3)];Q=[[h+1-(3-d)*int(j==i)for j in range(3)]for i in range(3)]
    v=[]
    for i in range(3):v.extend([P[i][:]for _ in range(a[i])]);v.extend([Q[i][:]for _ in range(z[i])])
    if any(min(row)<0 for row in v):return None
    assert len(v)==n
    B=[c for c,k in enumerate(canonical(n))for _ in range(k)];adj=[]
    for c,size in enumerate(canonical(n)):
        deg=[row[c]for row in v]
        if max(deg)>size:return None
        assert sum(deg)==t*size
        for _ in range(size):
            row=sorted(range(n),key=lambda j:(-deg[j],j))[:t]
            assert min(deg[j]for j in row)>0
            adj.append(row)
            for j in row:deg[j]-=1
        assert not any(deg)
    return adj,B

def run():
    here=Path(__file__).parent;table=json.loads((here/'small_fixed_tails.json').read_text());assert table==enumerate_table()
    profile_cases=profile_walks=orbit_walks=block_walks=uniform_walks=0;coverage=set();samples=[]
    for t in range(1,18):
        if t%3==0:continue
        h,d=divmod(t,3)
        for n in range(max(t,3),61):
            nn,s=divmod(n,3)
            for H in range(min(5,nn)+1):
                for z0 in range(H+1):
                    for z1 in range(H-z0+1):
                        data=realize(n,t,(z0,z1,H-z0-z1))
                        if data is None:continue
                        adj,B=data;core,meta=profile_core(adj,B);assert core is not None
                        profile_cases+=1;coverage.add((d,s,H%3))
                        # All nine outer residue pairs, plus larger outer triples.
                        for m,k in [(1,1),(1,2),(1,3),(2,1),(2,2),(2,3),(3,1),(3,2),(3,3),(4,7)]:verify(adj,complete(n,t,B,core['C'],m,k));profile_walks+=1
                        if t in (5,7,8)and s==1 and H==1 and len([r for r in samples if r['t']==t])==0:samples.append({'n':n,'t':t,'B':B,'adjacency':adj,'metadata':meta})
    for n in range(3,34,3):
        p=[(i+n//3)%n for i in range(n)]
        for t in range(1,n+1):
            adj=[[(i+j)%n for j in range(t)]for i in range(n)]
            for m,k in [(1,1),(2,3),(4,7)]:assert orbit(adj,p,p,m,k)['status']=='YES';orbit_walks+=1
            if t%3==0:
                core,_=profile_core(adj,[i%3 for i in range(n)]);assert core is not None;verify(adj,complete(n,t,core['B'],core['C'],5,8));uniform_walks+=1
    for n in range(4,28):
        s=n%3;size=n-s;p=list(range(n))
        for j in range(size):p[s+j]=s+(j+size//3)%size
        for t in sorted({1,n-1,n}):
            adj=[[j for j in range(n)if (j==i if t==1 else j!=i if t==n-1 else True)]for i in range(n)]
            for m,k in itertools.product([1,2,3,4],repeat=2):assert orbit(adj,p,p,m,k)['status']=='YES';orbit_walks+=1
    # Fixed B,C of size two, no fixed core edges; every degree is three.
    adj=[[2,3,4],[2,3,4],[0,1,2],[0,1,3],[0,1,4]];p=[0,1,3,4,2]
    for m,k in itertools.product(range(1,6),repeat=2):assert orbit(adj,p,p,m,k)['status']=='YES';orbit_walks+=1
    # Nonisomorphic component groups: circulant blocks with different cyclic offsets.
    for size in range(2,16):
        for t in range(1,size+1):
            adj=[]
            for group in range(3):
                for i in range(size):adj.append([group*size+(i+j+group)%size for j in range(t)])
            for complement in [False,True]:
                g=[[j for j in range(3*size)if j not in set(row)]for row in adj]if complement else adj
                for m,k in [(1,1),(2,3),(4,7)]:assert blocks(g,m,k,complement)['status']=='YES';block_walks+=1
    # UNKNOWN is deliberately retained for an uncovered input.
    generic={'adjacency':[[(i+j)%11 for j in range(4)]for i in range(11)]}
    assert dispatch(generic,1,1)['status']=='UNKNOWN'
    try:orbit([[0,1],[0,1]],[1,0],[0,1],1,1);raise AssertionError('invalid symmetry accepted')
    except ValueError:pass
    out={'status':'PASS','small_base_witnesses':54,'profile_instances':profile_cases,'profile_outer_walks':profile_walks,'residue_coverage':sorted(coverage),'orbit_outer_walks':orbit_walks,'component_outer_walks':block_walks,'uniform_profile_walks':uniform_walks,'UNKNOWN_and_invalid_input_checked':True}
    (here/'general_validation.json').write_text(json.dumps(out,indent=2));(here/'general_samples.json').write_text(json.dumps(samples,indent=2));print(json.dumps(out))
if __name__=='__main__':run()

