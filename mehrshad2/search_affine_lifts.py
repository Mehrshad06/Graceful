"""Try several AP decompositions of successful finite seeds."""
import json,itertools,time
from collections import Counter
from affine_lift_milp import solve,ROOT
OUT=ROOT/'results'/'affine_lift_seed_scan.json'
def specs(D,s):
    runs=[];seen=set()
    for start in sorted(D):
        L=1
        while start+s*L in D:L+=1
        for length in sorted(set([1,L])):
            key=(start,length)
            if key not in seen:seen.add(key);runs.append(key)
    for run in runs:yield [run]
    for a,b in itertools.combinations(runs,2):
        aa={a[0]+s*i for i in range(a[1])};bb={b[0]+s*i for i in range(b[1])}
        if not aa&bb:yield [a,b]
def main(fix_B=True):
    seeds=json.loads((ROOT/'results'/'proved_fixed_outer_catalog.json').read_text());rows=[];attempts=0;counts=Counter();start=time.monotonic()
    seeds=[c for c in seeds if (c['m0']%2 and c['B_step'] in [1,2] and c['k'] in [3,5,7])]
    for c in seeds:
        n=sum(c['parts']);L=c['layers'];found=False;local=0
        for s in range(1,2*n+1):
            for sp in specs(L[3],s):
                if s>n*len(sp):continue
                r=solve(c['parts'],L,sp,s,seconds=.4,fix_A=False,fix_B=fix_B);attempts+=1;local+=1;counts[r['status']]+=1
                if r['status']=='CERTIFIED_AFFINE_LIFT':
                    r.update(seed=c,stream_specs=sp);rows.append(r);found=True
                    print('FOUND',c['parts'],c['m0'],c['k'],'step',s,'streams',sp,r['proof'],flush=True)
                    break
            if found:break
        out=dict(attempts=attempts,counts=dict(counts),seconds=time.monotonic()-start,certified_lifts=rows,scope='Bounded proposed affine directions and AP partitions; no graph-negative conclusion')
        out['B_slopes_fixed']=fix_B
        dest=OUT if fix_B else OUT.with_name('affine_lift_free_B_scan.json')
        dest.write_text(json.dumps(out,indent=2),encoding='utf-8')
        print('SEED_DONE',c['parts'],c['m0'],c['k'],local,found,flush=True)
if __name__=='__main__':
    import sys
    main(fix_B='--free-B' not in sys.argv)
