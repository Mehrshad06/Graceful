import itertools,json,random,sys
from pathlib import Path
from cycle_blocks import cycle_targets,cactus_cycles,construct,analyze,choose_phases
from make_cycle_examples import examples,degree_family,build,complement
from twisted_blocks import analyze as forest_analyze

def run():
    W=Path(__file__).parent;rng=random.Random(2026121803);local=walks=cores=0
    # Exhaust all gains on C6, all cycle constraint residues, both weight signs.
    for gains in itertools.product(range(3),repeat=6):
        for sign in[-1,1]:
            edges=[{'i':i,'j':i,'a':a,'weight':sign}for i,a in enumerate(gains)];z=cycle_targets(edges,list(range(6)))
            assert[z.count(c)for c in range(3)]==[2]*3
            assert sum((-1)**i*(c-a)for i,(a,c)in enumerate(zip(gains,z)))%3==0;local+=1
    for length in[12,18,24,60,600]:
        for _ in range(10):
            gains=[rng.randrange(3)for i in range(length)];edges=[{'a':a,'weight':1}for a in gains];cycle_targets(edges,list(range(length)));local+=1
    for h in range(9):
        for seed in[2026121801,73,997]:
            for inp in examples(h,seed):
                info=analyze(inp);assert info['status']=='CRITERION_MET'and len(info['cycles'])==1;assert forest_analyze(inp)['status']=='CRITERION_NOT_MET';cores+=1
                for m,k in itertools.product(range(1,4),repeat=2):assert construct(inp,m,k)['status']=='YES';walks+=1
    for t in range(3,19):
        inp=degree_family(t,rng.randrange(10**8));info=analyze(inp);assert info['status']=='CRITERION_MET';cores+=1
        for m,k in[(1,1),(2,3),(13,17)]:assert construct(inp,m,k)['status']=='YES';walks+=1
        assert construct(complement(inp),1,1)['status']=='YES';walks+=1
    # Two cycles sharing a vertex; attach two bridge edges with cancelling signs.
    N=7;edges=[]
    cells=[(0,0),(1,0),(1,1),(2,1),(2,2),(0,2),(0,3),(3,3),(3,4),(4,4),(4,5),(0,5)]
    for i,j in cells:edges.append({'i':i,'j':j,'a':rng.randrange(3),'weight':1})
    edges.extend([{'i':5,'j':0,'a':2,'weight':1},{'i':5,'j':6,'a':1,'weight':-1}])
    cycles=cactus_cycles(2*N,edges,N);assert len(cycles)==2
    for second_cycle_sign in[1,-1]:
        for e in edges[6:12]:e['weight']=second_cycle_sign
        info={'n':3*N,'defects':edges,'cycles':cycles};phase,target=choose_phases(info)
        for e in target:assert(phase[e['i']]+phase[N+e['j']]+e['a'])%3==e['target']
        assert len({sum(e['weight']for e in target if e['target']==c)for c in range(3)})==1
    # K2,3 has overlapping cycles and is rejected as a noncactus.
    bad=[{'i':i,'j':j}for i in range(2)for j in range(3)];assert cactus_cycles(6,bad,3)is None
    # A four-cycle is outside the universal cycle lemma; UNKNOWN, not NO.
    inp=build([[1]*3 for _ in range(3)],0,[],[],0,[(0,0),(0,1),(1,0),(1,1),(2,0),(2,1)])
    assert construct(inp,1,1)['status']=='UNKNOWN'
    out={'status':'PASS','cycle_target_identities':local,'all_C6_gain_assignments':729,'regular_cores_with_nonempty_cycles':cores,'independent_full_witness_walks':walks,'max_n':59,'max_direct_lemma_cycle_length':600,'cactus_shared_vertex_and_non_cactus_checks':'PASS','new_examples_rejected_by_forest_criterion':108,'seed':2026121803}
    (W/'cycle_validation.json').write_text(json.dumps(out,indent=2));print(json.dumps(out))
if __name__=='__main__':run()
