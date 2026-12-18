"""An obstruction to one ordered-triple phase scheme, not to Ala graphs."""
import itertools,json,copy
from pathlib import Path
from make_cycle_examples import build
from cycle_blocks import structure,construct
from verify_all_outer import check

def run():
    # Four-regular on 12+12 vertices. Only the upper-left four blocks are defects.
    D=[[1,2,1,0],[2,1,0,1],[1,0,1,2],[0,1,2,1]]
    inp=build(D,0,[],[],0,[(0,0),(0,1),(1,0),(1,1)],19)
    # Set the four exceptional affine offsets to 1,0,0,0 exactly.
    for i,j in[(0,0),(0,1),(1,0),(1,1)]:
        d=D[i][j];a=int((i,j)==(0,0))
        for x in range(3):
            row=set(inp['adjacency'][3*i+x]);row.difference_update(range(3*j,3*j+3))
            row.update(3*j+y for y in range(3)if (y==(-x+a)%3)==(d==1));inp['adjacency'][3*i+x]=sorted(row)
    info=structure(inp);assert info['signed_total']==0;assert len(info['defects'])==4
    count=0
    for phase in itertools.product(range(3),repeat=8):
        T=[0]*3
        for e in info['defects']:T[(phase[e['i']]+phase[4+e['j']]+e['a'])%3]+=e['weight']
        assert T!=[0,0,0];count+=1
    # Reversing selected local orders is allowed when looking for another partition witness.
    repaired=None
    for mask in range(1,1<<8):
        candidate=copy.deepcopy(inp)
        for side,offset in [('B',0),('C',4)]:
            for i,g in enumerate(candidate[side+'_triples']):
                if mask>>(offset+i)&1:g[1],g[2]=g[2],g[1]
        if construct(candidate,1,1)['status']=='YES':repaired=candidate;break
    assert repaired is not None
    cert={'status':'ALL_OUTER_CERTIFIED','input':repaired,'n':12,'t':4,'seeds':[]}
    for m,k in itertools.product(range(1,4),repeat=2):
        o=construct(repaired,m,k);cert['seeds'].append({'m':m,'k':k,'witness':o['witness'],'verification':o['verification'],'method':o['method']})
    check(cert)
    out={'status':'PASS','scope':'prescribed ordered triples with slope +1 only','not_a_negative_Ala_graph':True,'original_input':inp,'symbolic_obstruction':{'alternating_weights':[1,-1,1,-1],'alternating_gain':1,'required_by_signed_balance':0},'exhausted_phase_assignments':count,'repair_reversed_triples_mask':mask,'positive_all_outer_certificate':cert}
    Path(__file__).with_name('phase_obstruction_and_repair.json').write_text(json.dumps(out,indent=2));print(json.dumps({'status':'PASS','phase_assignments':count,'repair_mask':mask,'positive_bases':9}))
if __name__=='__main__':run()
