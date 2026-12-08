"""Different B step/outer residue, exceptional-prefix count and slope.
All hits require an exact infinite-parameter certificate, not a fitted sample.
"""
import json
from symbolic_periodic_milp import solve,ROOT
OUT=ROOT/'results'/'diverse_symbolic_discovery.json'
def tasks():
    # Previously uncovered smallest disconnected core, then odd outer sizes.
    for parts in [(2,3),(5,),(7,)]:
        n=sum(parts)
        for m,g in [(3,3),(1,2),(1,3),(2,3)]:
            for delta in [2*n+1,2*n+3,3*n+1]:
                for prefix in [[[0,1]],[[0,3]],[[n,n+1]],[[0,1],[0,3]],[[0,1],[n,n+1]]]:
                    yield parts,delta,prefix,m,g
def main():
    rows=json.loads(OUT.read_text()) if OUT.exists() else []
    done={(tuple(r['parts']),r['D_start'],tuple(map(tuple,r['D_affine'])),r['m0'],r['B_step']) for r in rows}
    solved={(tuple(c['parts']),c['m0'],c['B_step']) for r in rows for c in r.get('incidental_certificates',[]) if c['proof']['k_min']<=3}
    for parts,delta,prefix,m,g in tasks():
        key=(parts,delta,tuple(map(tuple,prefix)),m,g)
        if key in done or (parts,m,g) in solved:continue
        r=solve(parts,delta,prefix,m,g,seconds=2.5);rows.append(r)
        for c in r.get('incidental_certificates',[]):
            if c['proof']['k_min']<=3:solved.add((tuple(c['parts']),c['m0'],c['B_step']))
        OUT.write_text(json.dumps(rows,indent=2),encoding='utf-8')
        print(parts,m,g,delta,prefix,r['status'],[(c['parts'],c['proof']['k_min']) for c in r.get('incidental_certificates',[])],flush=True)
if __name__=='__main__':main()
