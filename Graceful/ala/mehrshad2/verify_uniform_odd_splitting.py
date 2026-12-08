"""Independent certificate checks, product checks and whole-graph checks.
No enumeration or witness search is performed by this verifier.
"""
from pathlib import Path
import json,gzip,hashlib,random
from additive_lift_generators import load_certificate,generator_four,partition_word,split_seed,to_additive,is_additive
from lift_permutations import comp,inv,shape
from audit_t2 import R
from general_t2 import verify
ROOT=Path(__file__).resolve().parent

def check_certificate(cert):
    assert [r['rem'] for r in cert['residuals']]==list(range(7))
    for row in cert['residuals']:
        e=row['rem'];p=row['R'];q=row['S']
        assert sorted(p)==list(range(7+e)) and sorted(q)==list(range(e))
        assert sorted([i+j-6-e for i,j in enumerate(p)]+[i+j+1-e for i,j in enumerate(q)])==list(range(-e-3,e+4))
    four=[tuple(p) for p in cert['local_four']]
    assert all(is_additive(to_additive(p)) for p in four)
    got=comp(comp(inv(four[0]),four[1]),comp(inv(four[2]),four[3]))
    target=list(range(7));target[0],target[2]=target[2],target[0]
    assert got==tuple(target)

if __name__=='__main__':
    cert=load_certificate();check_certificate(cert);rng=random.Random(20261112);products=0;maxpairs=0
    for s in range(21,62,2):
        for _ in range(12):
            remaining=s;parts=[]
            while remaining:
                x=rng.randrange(1,remaining+1);parts.append(x);remaining-=x
            parts.sort();word=partition_word(s,parts,cert);got=tuple(range(s))
            for b,a in word:got=comp(got,comp(inv(b),a))
            assert shape(got)==tuple(parts);products+=1;maxpairs=max(maxpairs,len(word))
    cases=[(21,[10,11],1,1),(21,[1]*19+[2],2,3),(23,[4,9,10],3,2),(25,[12,13],1,2),(27,[8,19],2,1),(29,[7,7,15],3,3)]
    graphs=[]
    for s,parts,m,k in cases:
        length=len(partition_word(s,parts,cert));r=max(2,length);r+=(2-r)%4
        L,p=split_seed(R(m,r,k),[r],s,[parts],cert)
        assert p==sorted(r*x for x in parts)
        assert verify(m,k,p,sum(L,[]))
        witness=dict(m=m,k=k,s=s,base_half_length=r,partition=parts,parts=p,labels=L)
        raw=json.dumps(witness,separators=(',',':')).encode();name=f'uniform_split_s{s}_r{r}_m{m}_k{k}.json.gz'
        (ROOT/'results'/name).write_bytes(gzip.compress(raw))
        row={key:val for key,val in witness.items() if key!='labels'};row.update(pair_factors=length,witness=name,sha256=hashlib.sha256(raw).hexdigest());graphs.append(row);print(row,flush=True)
    summary=dict(residual_cases_verified=7,local_factorization_verified=True,random_monodromy_checks=products,max_pair_factors_checked=maxpairs,full_graph_checks=len(graphs),graphs=graphs,search_performed=False,full_goal_complete=False)
    summary['uniform_pair_bound']='s+2(s-number_of_parts) <= 3s-2'
    (ROOT/'results'/'uniform_odd_splitting_linear_verification.json').write_text(json.dumps(summary,indent=2),encoding='utf-8')
    print(json.dumps({k:v for k,v in summary.items() if k!='graphs'},indent=2))
