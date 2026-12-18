from pathlib import Path
import itertools,json,random,copy
from twisted_blocks import construct,analyze,validate
from make_examples import examples,random_regular,build,complement

def run():
    rng=random.Random(2026121605);walks=cores=nonempty=complement_walks=0;coverage=set()
    inputs=examples();local_checks=0
    # Check all 14 simple biregular 3x3 matrices and all nine phase pairs.
    for d in range(4):
        for perm in (list(itertools.permutations(range(3)))if d in [1,2]else[None]):
            for u,v in itertools.product(range(3),repeat=2):
                E=[0]*3
                for x,y in itertools.product(range(3),repeat=2):
                    if d==3 or d==1 and y==perm[x]or d==2 and y!=perm[x]:E[(x+u+y+v)%3]+=1
                if d in [0,3]:expected=[d]*3
                else:
                    sigma=(perm[1]-perm[0])%3;z=(perm[0]+u+v)%3
                    expected=[d]*3 if sigma==1 else[3*int(c==z)for c in range(3)]if d==1 else[3-3*int(c==z)for c in range(3)]
                assert E==expected;local_checks+=1
    # All nonempty degrees, arbitrary randomized regular block quotients.
    for N in range(3,13):
        for t in range(1,3*N+1):inputs.append(random_regular(N,t,rng))
    for inp in inputs:
        info=analyze(inp);assert info['status']=='CRITERION_MET';cores+=1;nonempty+=bool(info['defects'])
        for m,k in itertools.product(range(1,4),repeat=2):
            out=construct(inp,m,k);assert out['status']=='YES';walks+=1;coverage.add((info['n']%3,info['t']%3,m%3,k%3))
        assert construct(inp,10,14)['status']=='YES';walks+=1
        if info['t']<info['n']:
            assert construct(complement(inp),1,1)['status']=='YES';walks+=1;complement_walks+=1
    # r=1, with one fixed edge and no fixed-to-triple edges.
    inp=build([[1,1,2],[1,2,1],[2,1,1]],1,[[]],[[]],1,[(0,0),(0,1),(1,0)])
    # The rows here have degree four, but the fixed vertex degree one: must reject.
    try:analyze(inp);raise AssertionError('nonregular input accepted')
    except ValueError:pass
    # Genuine r=1: all row/column degree 3, one fixed neighbour adds one.
    inp=build([[1,1,1],[1,1,1],[1,1,1]],1,[[0,1,2]],[[0,1,2]],0,[(0,0),(0,1),(0,2)])
    # Fixed vertices degree9 while triples degree4, also invalid; do not silently infer regularity.
    try:analyze(inp);raise AssertionError('nonregular fixed degree accepted')
    except ValueError:pass
    # Three triple groups, t=4, fixed vertex attaches to exactly one triple.
    inp=build([[1,1,1],[1,1,2],[1,2,1]],1,[[0]],[[0]],1,[(0,0),(0,1),(0,2)])
    assert analyze(inp)['status']=='CRITERION_MET'
    for m,k in itertools.product(range(1,4),repeat=2):assert construct(inp,m,k)['status']=='YES';walks+=1;coverage.add((1,1,m%3,k%3))
    inp=build([[0,1,1],[1,1,1],[1,1,1]],1,[[0]],[[0]],0,[(0,1),(0,2),(1,0)])
    assert analyze(inp)['status']=='CRITERION_MET'
    for m,k in itertools.product(range(1,4),repeat=2):assert construct(inp,m,k)['status']=='YES';walks+=1;coverage.add((1,0,m%3,k%3))
    # Two defect edges of the same sign violate the signed-total hypothesis.
    bad=build([[1,1,1],[1,1,1],[1,1,1]],0,[],[],0,[(0,0),(0,1)])
    assert construct(bad,1,1)['status']=='UNKNOWN'
    # A four-edge defect cycle violates the forest hypothesis even if more edges balance W.
    cycle=build([[1]*3 for _ in range(3)],0,[],[],0,[(0,0),(0,1),(1,0),(1,1),(2,0),(2,1)])
    assert construct(cycle,1,1)['status']=='UNKNOWN'
    # Explicit singletons/two-singletons and all tiny regular cores.
    for adj in [[[0]],[[0],[1]],[[0,1],[0,1]]]:
        assert construct({'adjacency':adj},1,1)['status']=='YES';walks+=1
    obstructions=[]
    for inp in examples():
        info=analyze(inp);sign={(b['i'],b['j']):b['sigma']for b in info['blocks']if b['d']in[1,2]}
        cycles=[]
        for i,h in itertools.combinations(range(3),2):
            for j,k in itertools.combinations(range(3),2):
                edges=[(i,j),(h,j),(h,k),(i,k)]
                if all(e in sign for e in edges)and __import__('functools').reduce(lambda a,e:a*sign[e]%3,edges,1)==2:cycles.append(edges)
        assert cycles;obstructions.append({'n':info['n'],'t':info['t'],'inconsistent_sign_rectangle':cycles[0],'meaning':'No order-three action rotating each prescribed triple while preserving each group setwise. This does not rule out every other automorphism.'})
    (Path(__file__).parent/'fiber_symmetry_obstructions.json').write_text(json.dumps(obstructions,indent=2))
    out={'status':'PASS','local_block_identities':local_checks,'regular_block_cores':cores+2,'cores_with_nonempty_defects':nonempty+2,'full_independent_witness_walks':walks,'complement_walks_included':complement_walks,'max_n':36,'n11_degrees':[4,5,6,7],'residue_combinations_checked':len(coverage),'failed_hypotheses_not_negative_graphs':True,'seed':2026121605}
    W=Path(__file__).parent;(W/'block_validation.json').write_text(json.dumps(out,indent=2));print(json.dumps(out))
if __name__=='__main__':run()
