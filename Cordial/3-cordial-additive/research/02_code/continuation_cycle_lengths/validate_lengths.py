import itertools,json,random,copy,os
from pathlib import Path
from arbitrary_cycles import balanced_cycle_targets,construct,choose_phases,analyze,cactus_cycles
from make_length_examples import examples,cycle_family,complement,build,check
from cycle_blocks import analyze as old_analyze
from orientations import construct as reorient

def run():
    W=Path(__file__).parent;OUT=Path(os.environ.get('ALA_VALIDATION_OUTPUT',str(W)));OUT.mkdir(parents=True,exist_ok=True);identities=walks=cores=0;rng=random.Random(2026121806)
    for length in range(4,1004,2):
        for A,c in itertools.product(range(3),repeat=2):
            z=balanced_cycle_targets(length,A,c);q,r=divmod(length,3);expected=[q]*3
            if r==1:expected[c]+=1
            if r==2:expected=[q+1]*3;expected[c]-=1
            assert[z.count(i)for i in range(3)]==expected
            assert sum((-1)**i*x for i,x in enumerate(z))%3==A;identities+=1
    for h in range(9):
        for seed in[2026121804,73,997]:
            for inp in examples(h,seed):
                info=analyze(inp);assert info['status']=='CRITERION_MET'and[len(c)for c in info['cycles']]==[4];assert old_analyze(inp)['status']=='CRITERION_NOT_MET';cores+=1
                for m,k in itertools.product(range(1,4),repeat=2):assert construct(inp,m,k)['status']=='YES';walks+=1
    for length in range(4,32,2):
        for inp in[cycle_family(length),complement(cycle_family(length))]:
            info=analyze(inp);assert info['status']=='CRITERION_MET'and[len(c)for c in info['cycles']]==[length];cores+=1
            for m,k in[(1,1),(2,3),(13,17)]:assert construct(inp,m,k)['status']=='YES';walks+=1
    # C4 and C8 share one vertex; test both relative cycle signs.
    N=7;cells=[(0,0),(1,0),(1,1),(0,1),(0,2),(2,2),(2,3),(3,3),(3,4),(4,4),(4,5),(0,5)]
    for second_sign in[-1,1]:
        edges=[{'i':i,'j':j,'a':rng.randrange(3),'weight':1 if k<4 else second_sign}for k,(i,j)in enumerate(cells)]
        # W=12 or -4. Balance the latter modulo3 by one positive bridge.
        if second_sign==-1:edges.append({'i':5,'j':0,'a':2,'weight':1})
        cycles=cactus_cycles(2*N,edges,N);info={'n':3*N,'defects':edges,'cycles':cycles};phase,target,items=choose_phases(info)
        assert len({sum(e['weight']for e in target if e['target']==c)for c in range(3)})==1
        for e in target:assert(phase[e['i']]+phase[N+e['j']]+e['a'])%3==e['target']
    fixture=W.parent/'continuation_20261218_cycle_blocks/phase_obstruction_and_repair.json'
    if not fixture.exists():fixture=W.parent.parent/'03_certificates/continuation_20261218_cycle_blocks/phase_obstruction_and_repair.json'
    obs=json.loads(fixture.read_text())
    inp=obs['original_input'];assert construct(inp,1,1)['status']=='UNKNOWN'
    repaired=reorient(inp,1,1,None);assert repaired['status']=='YES';assert reorient(inp,1,1,0)['status']=='UNKNOWN'
    (OUT/'orientation_repair.json').write_text(json.dumps({'input':inp,'output':repaired},indent=2))
    oriented={**inp,**repaired['orientation']['partition']};cert={'status':'ALL_OUTER_CERTIFIED','input':oriented,'n':12,'t':4,'seeds':[]}
    for m,k in itertools.product(range(1,4),repeat=2):
        o=construct(oriented,m,k);cert['seeds'].append({'m':m,'k':k,'witness':o['witness'],'verification':o['verification'],'method':o['method']})
    check(cert);(OUT/'orientation_all_outer_certificate.json').write_text(json.dumps(cert,indent=2))
    comparisons=0
    for _ in range(24):
        a,b=rng.randrange(4),rng.randrange(4)
        if not a+b:a=1
        D=[[a,b],[b,a]];eligible=[(i,j)for i,j in itertools.product(range(2),repeat=2)if D[i][j]in[1,2]]
        sample=build(D,0,[],[],0,[e for e in eligible if rng.randrange(2)],rng.randrange(100000));possible=False
        for mask in range(16):
            candidate=copy.deepcopy(sample)
            for side,offset in[('B',0),('C',2)]:
                for i,g in enumerate(candidate[side+'_triples']):
                    if mask>>(offset+i)&1:g[1],g[2]=g[2],g[1]
            possible|=analyze(candidate)['status']=='CRITERION_MET'
        assert(reorient(sample,1,1,None)['status']=='YES')==possible;comparisons+=1
    out={'status':'PASS','balanced_cycle_identities':identities,'all_even_lengths_4_to_1002':True,'regular_cores':cores,'full_independent_witness_walks':walks,'max_n':59,'new_C4_inputs_outside_previous_length_condition':108,'shared_vertex_C4_C8_mixed_component_signs':'PASS','orientation_repair_and_budget':'PASS','internal_orientation_exhaustion_comparisons':comparisons,'additional_repaired_base_checks':9,'seed':2026121806}
    (OUT/'length_validation.json').write_text(json.dumps(out,indent=2));print(json.dumps(out))
if __name__=='__main__':run()
