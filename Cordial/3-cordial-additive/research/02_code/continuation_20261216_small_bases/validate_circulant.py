from pathlib import Path
import itertools,json,random
from circulant_all_degrees import construct,construct_core,choose_shift,from_matrix
from core_completion import canonical

def core_walk(n,S,B,C):
    E=[0]*3
    for i in range(n):
        for d in S:E[(B[i]+C[(i+d)%n])%3]+=1
    K,r=divmod(n*len(S),3);assert E==[K+r,K,K]

def run():
    graphs=walks=large=0;coverage=set();rng=random.Random(2026121603);samples=[]
    for n in range(1,11):
        for mask in range(1,1<<n):
            S=[d for d in range(n)if mask>>d&1];core=construct_core(n,S);core_walk(n,S,core['B'],core['C']);graphs+=1
            for m,k in itertools.product(range(1,4),repeat=2):
                out=construct(n,S,m,k);assert out['status']=='YES';walks+=1;coverage.add((n%3,len(S)%3,m%3,k%3))
            if n in[7,8]and len(S)==4 and core['shift'] and not any(x['input']['n']==n for x in samples):samples.append({'input':{'n':n,'offsets':S},'output':construct(n,S,1,1)})
    for n in [11,13,14,17,20,31,32,59,60,61,100,101,300,301,302,999,1000,1001]:
        degrees=sorted({1,2,3,4,n//2,n-3,n-2,n-1,n})
        for t in degrees:
            S=sorted(rng.sample(range(n),t));core=construct_core(n,S);core_walk(n,S,core['B'],core['C']);large+=1
            if n<=101:
                assert construct(n,S,4,7)['status']=='YES';walks+=1
    # Check the O(1) count update against independently recounted translated sets.
    updates=0
    for n in range(2,50):
        if n%3==0:continue
        S=set(rng.sample(range(n),rng.randrange(1,n+1)));a=0;special=2 if n%3==1 else 1;count=sum(x%3==special for x in S);sgn=1 if n%3==1 else-1
        for _ in range(n):
            assert count==sum(((x+a)%n)%3==special for x in S)
            count+=sgn*(int((n-1-a)%n in S)-int((n-2-a)%n in S));a=(a+3)%n;updates+=1
    assert from_matrix([[0,1],[0,1]])==[0,1]
    here=Path(__file__).parent;out={'status':'PASS','all_nonempty_offset_sets_n_le_10':graphs,'large_random_cores':large,'independent_core_n_max':1001,'complete_outer_walks':walks,'residue_combinations':len(coverage),'count_updates_independently_checked':updates,'seed':2026121603}
    (here/'circulant_validation.json').write_text(json.dumps(out,indent=2));(here/'circulant_samples.json').write_text(json.dumps(samples,indent=2));print(json.dumps(out))
if __name__=='__main__':run()
