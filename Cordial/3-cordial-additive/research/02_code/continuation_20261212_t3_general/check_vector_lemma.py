"""Exhaustive finite audit of the ALL-n vector proof, not a graph enumeration."""
import argparse,json,time
from pathlib import Path
from cubic_constructor import assign_roots
p=argparse.ArgumentParser();p.add_argument('--max-n',type=int,default=24);p.add_argument('--output',required=True)
a=p.parse_args();start=time.perf_counter();checked=exceptions=0;case_counts={}
roots=((1,-1,0),(0,1,-1),(-1,0,1))
for n in range(1,a.max_n+1):
    s=n%3
    for d in range(-n,n+1):
        D=(d,d,d) if s==0 else (d+1,d,d-1) if s==1 else (d-1,d,d+1)
        length=sum(abs(x) for x in D)
        if length>n:continue
        maximum=(n-length)//2
        for k0 in range(maximum+1):
            for k1 in range(maximum-k0+1):
                for k2 in range(maximum-k0-k1+1):
                    K=(k0,k1,k2);z=n-length-2*sum(K)
                    P=[max(D[i],0)+K[i]for i in range(3)];N=[max(-D[i],0)+K[i]for i in range(3)]
                    types=[(1,i)for i in range(3)for _ in range(P[i])]+[(-1,i)for i in range(3)for _ in range(N[i])]+[None]*z
                    C,log=assign_roots(types)
                    expected_exception=(s==0 and z==1 and d==0 and sum(x>0 for x in K)==1)
                    if C is None:
                        assert expected_exception,(n,D,K,z)
                        exceptions+=1
                    else:
                        assert not expected_exception
                        # Independent direct coordinate calculation, without rotation helper.
                        cnt=[0,0,0];out=[0,0,0]
                        for item,c in zip(types,C):
                            cnt[c]+=1
                            if item:
                                sign,i=item;v=roots[i]
                                for r in range(3):out[(r+c)%3]+=sign*v[r]
                        assert out==[0,0,0] and max(cnt)-min(cnt)<=1,(n,D,K,z,C,cnt,out)
                    case_counts[log['case']]=case_counts.get(log['case'],0)+1
                    checked+=1
report={'status':'PASS','max_n':a.max_n,'admissible_histograms_checked':checked,'exactly_classified_abstract_exceptions':exceptions,'case_counts':case_counts,'seconds':time.perf_counter()-start,'all_n_proof_is_separate_from_this_finite_audit':True}
Path(a.output).write_text(json.dumps(report,indent=2),encoding='utf8');print(json.dumps(report))
