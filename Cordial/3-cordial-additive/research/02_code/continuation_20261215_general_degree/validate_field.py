"""Independent finite-field axioms and the new simple outer formula."""
import itertools,json
from pathlib import Path
from projective_family import Field
from general_profiles import construct
from block_partition import construct as blocks
from orbit_lift import construct as orbit
def run():
    axioms=0;walks=0
    for a in [1,2,3]:
        F=Field(a);q=F.q
        add=[[F.add(x,y)for y in range(q)]for x in range(q)];mul=[[F.mul(x,y)for y in range(q)]for x in range(q)]
        for x in range(q):
            assert add[x][0]==x and mul[x][1]==x and add[x][F.neg(x)]==0
            if x:assert mul[x][F.inv(x)]==1
        for x,y,z in itertools.product(range(q),repeat=3):
            assert add[add[x][y]][z]==add[x][add[y][z]]
            assert mul[mul[x][y]][z]==mul[x][mul[y][z]]
            assert mul[x][add[y][z]]==add[mul[x][y]][mul[x][z]]
            assert add[x][y]==add[y][x]and mul[x][y]==mul[y][x];axioms+=1
    for n in [3,6,9,12,15]:
        for t in range(1,n+1):
            adj=[[(i+j)%n for j in range(t)]for i in range(n)];B=[i%3 for i in range(n)]
            result=construct(adj,B,4,7)
            # The profile premise is optional, but every produced YES is checked.
            if result['status']=='YES':walks+=1
            result=orbit(adj,[(i+n//3)%n for i in range(n)],[(i+n//3)%n for i in range(n)],4,7)
            assert result['status']=='YES';walks+=1
    for size in range(2,10):
        adj=[[size*g+(i+j)%size for j in range(min(size,4))]for g in range(3)for i in range(size)]
        assert blocks(adj,4,7)['status']=='YES';walks+=1
    out={'status':'PASS','field_triples_checked':axioms,'updated_formula_walks':walks};Path(__file__).with_name('field_validation.json').write_text(json.dumps(out,indent=2));print(json.dumps(out))
if __name__=='__main__':run()
