"""Freeze only exact, successful symbolic certificates; never solver negatives."""
from pathlib import Path
import gzip,json
from periodic_prefix import certify
from odd_cycle_even_outer import seeds
ROOT=Path(__file__).resolve().parent
SOURCES=['larger_odd_cycles_variable_B.json.gz','larger_odd_cycles_packed_AB.json.gz','milp_periodic_core_discovery.json','milp_periodic_cuts_discovery.json','symbolic_multicore_discovery.json','symbolic_growth_discovery.json','presolved_symbolic_growth.json','free_A_symbolic_discovery.json','odd_outer_seed3_symbolic.json']
def main():
    best={}
    def visit(obj,source):
        if isinstance(obj,list):
            for item in obj:visit(item,source)
        if not isinstance(obj,dict):return
        if all(k in obj for k in ['parts','B_order','C_affine','D_start','m0','B_step']):
            proof=certify(obj)
            if proof is None:return
            c={k:v for k,v in obj.items() if k not in ['proof','source']};c['proof']=proof;c['source']=source
            key=(tuple(c['parts']),c['m0'],c['B_step'])
            if key not in best or proof['k_min']<best[key]['proof']['k_min']:best[key]=c
        for val in obj.values():
            if isinstance(val,(dict,list)):visit(val,source)
    for c in seeds().values():visit(c,'odd_cycle_even_outer.py')
    for name in SOURCES:
        p=ROOT/'results'/name
        if p.exists():visit(json.loads(gzip.open(p,'rt').read() if name.endswith('.gz') else p.read_text()),name)
    out=sorted(best.values(),key=lambda c:(sum(c['parts']),c['parts'],c['m0'],c['B_step']))
    (ROOT/'results'/'proved_periodic_catalog.json').write_text(json.dumps(out,indent=2),encoding='utf-8')
    for c in out:print(c['parts'],'m=',c['m0'],'mod',c['B_step'],'k >=',c['proof']['k_min'])
    print('TOTAL',len(out))
if __name__=='__main__':main()
