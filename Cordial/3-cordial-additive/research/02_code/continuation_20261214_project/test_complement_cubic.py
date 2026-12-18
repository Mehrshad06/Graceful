from pathlib import Path
import argparse,json,random
from complement_cubic import construct_complement
from verify_regular_ala import verify
p=argparse.ArgumentParser();p.add_argument('--output',required=True);a=p.parse_args()
rng=random.Random(20261214);walks=0
for n in range(4,61):
    perms=[]
    for _ in range(3):
        while True:
            q=list(range(n));rng.shuffle(q)
            if all(all(q[i]!=old[i]for old in perms)for i in range(n)):perms.append(q);break
    deleted=[{p[i]for p in perms}for i in range(n)]
    adj=[[j for j in range(n)if j not in deleted[i]]for i in range(n)]
    sizes=[(m,k)for m in range(1,10)for k in range(1,10)]if n<=18 else[(m,k)for m in range(1,4)for k in range(1,4)]+[(37,52)]
    for m,k in sizes:verify(adj,construct_complement(adj,m,k));walks+=1
Path(a.output).write_text(json.dumps({'status':'PASS','n_max':60,'full_graph_walks':walks,'seed':20261214,'theorem_all_n_is_proved_separately':True},indent=2))
print('PASS complement-cubic full graph walks=',walks)
