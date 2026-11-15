"""Free outer labels as well as core topology in symbolic certificates."""
import json
from symbolic_periodic_milp import solve,ROOT
OUT=ROOT/'results'/'free_A_symbolic_discovery.json'
def main():
    rows=json.loads(OUT.read_text()) if OUT.exists() else []
    done={(tuple(r['parts']),r['m0'],r['B_step'],r['D_start'],tuple(map(tuple,r['D_affine']))) for r in rows}
    solved={(tuple(c['parts']),c['m0'],c['B_step']) for r in rows for c in r.get('incidental_certificates',[]) if c['proof']['k_min']<=3}
    for parts,m,g in [((5,),1,2),((2,3),2,2),((5,),3,3),((2,3),1,2),((7,),1,2),((2,3),3,3)]:
        n=sum(parts)
        for delta in [2*n+1,2*n+3,3*n+1,n+1]:
            for prefix in [[[0,1]],[[0,3]],[[n,n+1]],[[0,1],[0,3]],[[0,1],[n,n+1]]]:
                if (parts,m,g) in solved:break
                key=(parts,m,g,delta,tuple(map(tuple,prefix)))
                if key in done:continue
                r=solve(parts,delta,prefix,m,g,seconds=3,free_A=True);rows.append(r)
                for c in r.get('incidental_certificates',[]):
                    if c['proof']['k_min']<=3:solved.add((tuple(c['parts']),c['m0'],c['B_step']))
                OUT.write_text(json.dumps(rows,indent=2),encoding='utf-8')
                print(parts,m,g,delta,prefix,r['status'],[(c['parts'],c['proof']['k_min']) for c in r.get('incidental_certificates',[])],flush=True)
if __name__=='__main__':main()
