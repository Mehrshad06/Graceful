"""Independently verify constrained-label obstructions and unconstrained YES.

Every saved obstruction concerns fixed B, m=k=1. All three actual graphs also
get nine independently verified positive base witnesses with changed B labels.
"""
import itertools,json,subprocess,sys
from pathlib import Path
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent/'continuation_20261216_unrestricted_outer'))
from exact_ala import validate,verify
from certify_all_outer import certify
from verify_all_outer import check

def realize(data):
    n,t=data['n'],data['t'];profiles=[row['h'][:]for row in data['profiles']for _ in range(row['count'])];B=[];adj=[]
    for color,size in enumerate(data['beta']):
        demand=[h[color]for h in profiles]
        for _ in range(size):
            neighbors=sorted(range(n),key=lambda j:(-demand[j],j))[:t];assert min(demand[j]for j in neighbors)>0
            for j in neighbors:demand[j]-=1
            adj.append(neighbors);B.append(color)
        assert not any(demand)
    validate(adj,1,1)
    return adj,B,profiles

def brute_fixed_B(adj,B):
    n=len(adj);beta=[B.count(i)for i in range(3)];tested=0
    for C in itertools.product(range(3),repeat=n):
        tested+=1;gamma=[C.count(i)for i in range(3)];K=[0]*3
        for b,row in enumerate(adj):
            for c in row:K[(B[b]+C[c])%3]+=1
        for a,d in itertools.product(range(3),repeat=2):
            V=[beta[i]+gamma[i]+int(i==a)+int(i==d)for i in range(3)]
            if max(V)-min(V)>1:continue
            E=[K[i]+beta[(i-a)%3]+gamma[(i-d)%3]for i in range(3)]
            if max(E)-min(E)<=1:return {'status':'YES','C':C,'A':[a],'D':[d],'tested_C':tested}
    return {'status':'NO_FIXED_B_COMPLETION','m':1,'k':1,'tested_C':tested,'not_a_negative_graph':True}

def run():
    rows=[]
    for name in ['profile_probe','profile_probe_odd','profile_probe_mod2']:
        process=subprocess.run([str(HERE/(name+'.exe')),'4','12'],capture_output=True,text=True,check=True);probe=json.loads(process.stdout);assert probe['status']=='FIXED_B_OBSTRUCTION'
        adj,B,h=realize(probe);negative=brute_fixed_B(adj,B);assert negative['status']=='NO_FIXED_B_COMPLETION'
        positive=certify({'adjacency':adj});assert positive['status']=='ALL_OUTER_CERTIFIED';check(positive)
        rows.append({'probe':name,'profile_search':probe,'input':{'adjacency':adj,'fixed_B':B},'fixed_B_check':negative,'positive_all_outer_certificate':positive})
    (HERE/'fixed_B_obstructions.json').write_text(json.dumps(rows,indent=2));report={'status':'PASS','obstruction_inputs':3,'all_C_assignments_exhausted':sum(r['fixed_B_check']['tested_C']for r in rows),'independently_checked_positive_bases':27,'not_negative_Ala_graphs':True}
    (HERE/'probe_validation.json').write_text(json.dumps(report,indent=2));print(json.dumps(report))
if __name__=='__main__':run()
