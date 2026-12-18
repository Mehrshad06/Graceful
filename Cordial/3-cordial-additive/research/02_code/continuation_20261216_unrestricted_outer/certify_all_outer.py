"""Complete recognition for ONE core and ALL positive m,k via nine base graphs.

Fast core criterion is optional and bounded. With --unlimited, unresolved bases
use complete full-Ala enumeration. An exhausted sufficient criterion is NOT NO.
"""
import argparse,json,sys,subprocess,tempfile
from pathlib import Path
from exact_ala import validate,verify,decide
from core_completion import canonical
from finish_core import complete
from universal_outer import construct as outer_construct,core_counts
HERE=Path(__file__).resolve().parent

def prior(inp,m,k):
    folder=HERE.parent/'continuation_20261215_general_degree'
    if not(folder/'construct_general.py').exists():return {'status':'UNKNOWN'}
    sys.path.insert(0,str(folder))
    from construct_general import construct
    return construct(inp,m,k)

def criterion(adj,budget):
    exe=HERE/'core_bridge.exe';n=len(adj)
    if not budget or n>120 or not exe.exists():return {'status':'NOT_RUN'}
    with tempfile.TemporaryDirectory()as temp:
        rowsets=[set(row)for row in adj];p=Path(temp)/'matrix.txt';p.write_text(' '.join(''.join('1'if j in row else'0'for j in range(n))for row in rowsets))
        result=json.loads(subprocess.check_output([str(exe),str(p),str(budget)],text=True))
    if result['status']=='YES':
        K,r=divmod(n*len(adj[0]),3)
        if [result['B'].count(i)for i in range(3)]!=list(canonical(n))or[result['C'].count(i)for i in range(3)]!=list(canonical(n))or core_counts(adj,result['B'],result['C'])!=[K+r,K,K]:raise ValueError('invalid native core witness')
    return result

def certify(inp,core_budget=2000000,exact_budget=0,exact_only=False):
    adj=inp['adjacency'];n,t=validate(adj,1,1);fast=criterion(adj,core_budget)if not exact_only else{'status':'NOT_RUN'};seeds=[];attempts=[]
    for m in range(1,4):
        for k in range(1,4):
            w=None;method=None
            if fast['status']=='YES':w=complete(n,t,fast['B'],fast['C'],m,k);method='CONCENTRATED_CORE'
            elif not exact_only:
                result=prior(inp,m,k)
                if result['status']!='YES':result=outer_construct(adj,m,k)
                if result['status']=='YES':w=result['witness'];method=result.get('method',result.get('metadata',{}).get('method','PREVIOUS_PROOF'))
            if w is None and(exact_budget is None or exact_budget>0):
                result=decide(adj,m,k,exact_budget)
                if result['status']=='NO':return {'status':'COUNTEREXAMPLE','scope':'this finite core at the specified outer base only','m':m,'k':k,'exact_result':result,'input':inp}
                if result['status']=='YES':w=result['witness'];method='COMPLETE_FINITE_DECISION'
                else:attempts.append({'m':m,'k':k,'status':'UNKNOWN','attempts':result['attempts']})
            if w is not None:seeds.append({'m':m,'k':k,'witness':w,'verification':verify(adj,w),'method':method})
    status='ALL_OUTER_CERTIFIED'if len(seeds)==9 else'UNKNOWN'
    return {'status':status,'scope':'this finite core; every positive outer size if all nine seeds present','input':inp,'n':n,'t':t,'core_search':fast,'seeds':seeds,'exact_attempts':attempts,'missing_bases':[[m,k]for m in range(1,4)for k in range(1,4)if not any(s['m']==m and s['k']==k for s in seeds)]}

def lift(certificate,m,k):
    if certificate['status']!='ALL_OUTER_CERTIFIED' or min(m,k)<1:raise ValueError('complete nine-base certificate and positive sizes required')
    mb=(m-1)%3+1;kb=(k-1)%3+1;seed=next(s['witness']for s in certificate['seeds']if(s['m'],s['k'])==(mb,kb));w={key:seed[key][:]for key in['A','B','C','D']}
    w['A']=[i%3 for i in range(m-mb)]+w['A'];w['D']=[i%3 for i in range(k-kb)]+w['D'];w.update(m=m,k=k,n=certificate['n'],t=certificate['t'])
    return {'status':'YES','witness':w,'verification':verify(certificate['input']['adjacency'],w)}

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('output');p.add_argument('--core-budget',type=int,default=2000000);p.add_argument('--exact-budget',type=int,default=0);p.add_argument('--unlimited',action='store_true');p.add_argument('--exact-only',action='store_true');a=p.parse_args()
    if a.core_budget<0 or a.exact_budget<0:p.error('budgets must be nonnegative')
    inp=json.loads(Path(a.input).read_text(encoding='utf-8-sig'))
    if'adjacency'not in inp:inp['adjacency']=[[j for j,x in enumerate(row)if x=='1']for row in inp['rows']]
    Path(a.output).write_text(json.dumps(certify(inp,a.core_budget,None if a.unlimited else a.exact_budget,a.exact_only),indent=2),encoding='utf8')
