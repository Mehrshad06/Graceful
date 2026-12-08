import json
from symbolic_periodic_milp import solve,ROOT
OUT=ROOT/'results'/'symbolic_growth_discovery.json'
def main():
    rows=json.loads(OUT.read_text()) if OUT.exists() else []
    for n in [19,21,23,25,27,29,31]:
        if any(r['parts']==[n] and r['status']=='CERTIFIED_PARAMETER_FAMILY' for r in rows):continue
        for d in [5,3,7]:
            if any(r['parts']==[n] and r['D_affine']==[[0,d]] for r in rows):continue
            r=solve([n],2*n+3,[[0,d]],seconds=6);rows.append(r)
            OUT.write_text(json.dumps(rows,indent=2),encoding='utf-8')
            print(n,d,r['status'],[(c['parts'],c['proof']['k_min']) for c in r['incidental_certificates']],flush=True)
            if r['status']=='CERTIFIED_PARAMETER_FAMILY':break
if __name__=='__main__':main()
