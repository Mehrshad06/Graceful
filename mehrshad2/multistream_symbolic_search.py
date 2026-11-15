"""Search parity-dependent families with genuinely different D progressions."""
import json
from symbolic_periodic_milp import solve,ROOT
OUT=ROOT/'results'/'multistream_symbolic_discovery.json'
def main():
    rows=json.loads(OUT.read_text()) if OUT.exists() else []
    done={(tuple(r['parts']),r['m0'],r['B_step'],tuple(r['D_offsets']),tuple(map(tuple,r['D_affine']))) for r in rows}
    solved={(tuple(c['parts']),c['m0'],c['B_step'],c['proof']['k_residue']) for r in rows for c in r.get('incidental_certificates',[]) if c['proof']['k_min']<=5}
    for parts,m,g in [((5,),1,1),((5,),1,2),((2,3),2,2),((5,),3,3),((2,3),1,1),((7,),1,1)]:
        n=sum(parts);p=2*n
        for E in [1,0,2]:
            if (parts,m,g,E%2) in solved:continue
            prefixes={0:[[]],1:[[[0,1]],[[0,3]],[[p,n+1]]],2:[[[0,1],[0,3]],[[0,1],[p,n+1]]] }[E]
            for first in [n+1,2*n+1,2*n+3,3*n+1]:
                for gap in [1,2,n-1,n,n+1]:
                    for prefix in prefixes:
                        if (parts,m,g,E%2) in solved:break
                        offsets=[first,first+gap]
                        key=(parts,m,g,tuple(offsets),tuple(map(tuple,prefix)))
                        if key in done:continue
                        r=solve(parts,first,prefix,m,g,seconds=2,free_A=True,offsets=offsets);rows.append(r)
                        for c in r.get('incidental_certificates',[]):
                            if c['proof']['k_min']<=5:solved.add((tuple(c['parts']),c['m0'],c['B_step'],c['proof']['k_residue']))
                        OUT.write_text(json.dumps(rows,indent=2),encoding='utf-8')
                        if r.get('incidental_certificates'):print(parts,m,g,offsets,prefix,[(c['parts'],c['proof']) for c in r['incidental_certificates']],flush=True)
        print('FINISHED',parts,m,g,'trials',len(rows),flush=True)
if __name__=='__main__':main()
