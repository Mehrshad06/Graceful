"""Audit the proposed fixed-B cycle generalization; failure is only a method failure."""
from pathlib import Path
import argparse,json,sys
HERE=Path(__file__).resolve().parent
for candidate in [HERE.parent/'continuation_20261212_t3_general',HERE.parent.parent/'continuation_20261212_t3_general/code']:
    if(candidate/'cubic_constructor.py').exists():sys.path.insert(0,str(candidate));break
from cubic_constructor import counts,rotate,canonical
def matching(adj):
    n=len(adj);M=[-1]*n;mb=[-1]*n
    for start in range(n):
        q=[start];seen={start};pre={};end=None
        for b in q:
            for c in adj[b]:
                if c in pre:continue
                pre[c]=b
                if M[c]<0:end=c;break
                nxt=M[c]
                if nxt not in seen:seen.add(nxt);q.append(nxt)
            if end is not None:break
        assert end is not None
        while end!=-1:
            b=pre[end];old=mb[b];mb[b]=end;M[end]=b;end=old
    return M
def cycle_B(adj):
    n=len(adj);left=[row[:]for row in adj]
    for _ in range(len(adj[0])-2):
        M=matching(left)
        for c,b in enumerate(M):left[b].remove(c)
    col=[[]for _ in range(n)]
    for b,row in enumerate(left):
        for c in row:col[c].append(b)
    F=[[]for _ in range(n)]
    for c,(a,b)in enumerate(col):F[a].append((b,c));F[b].append((a,c))
    B=[-1]*n;offset=0
    for start in range(n):
        if B[start]>=0:continue
        seq=[];at=start;previous=-1
        while True:
            seq.append(at);at,previous=next((v,e)for v,e in F[at]if e!=previous)
            if at==start:break
        base=[i%3 for i in range(len(seq))]
        if len(seq)%3==1:base[-1]=1
        desired=counts([(offset+i)%3 for i in range(len(seq))]);shift=next(s for s in range(3)if rotate(counts(base),s)==desired)
        for v,c in zip(seq,base):B[v]=(c+shift)%3
        offset+=len(seq)
    if n%3==2:B=[(c+1)%3 for c in B]
    return B
def fixed_C(adj,B):
    n=len(adj);t=len(adj[0]);cap=list(canonical(n));K,r=divmod(n*t,3);target=[K+r,K,K]
    h=[[0]*3 for _ in range(n)]
    for b,row in enumerate(adj):
        for c in row:h[c][B[b]]+=1
    order=sorted(range(n),key=lambda j:max(h[j])-min(h[j]),reverse=True);E=[0,0,0];C=[0]*n;nodes=0
    def dfs(d):
        nonlocal nodes
        nodes+=1
        if d==n:return E==target
        j=order[d]
        for c in range(3):
            if not cap[c]:continue
            inc=[h[j][(z-c)%3]for z in range(3)]
            if any(E[z]+inc[z]>target[z]for z in range(3)):continue
            cap[c]-=1;C[j]=c
            for z in range(3):E[z]+=inc[z]
            if dfs(d+1):return True
            for z in range(3):E[z]-=inc[z]
            cap[c]+=1
        return False
    ok=dfs(0);return ok,C,nodes,h
p=argparse.ArgumentParser();p.add_argument('input');p.add_argument('output');p.add_argument('--limit',type=int,default=20000);a=p.parse_args()
tested=0;bad=None
with Path(a.input).open()as f:
    for line in f:
        line=line.strip();N=ord(line[0])-63;n=N//2;bits=[ord(c)-63 for c in line[1:]];adj=[[]for _ in range(n)]
        for c in range(n):
            j=n+c;off=j*(j-1)//2
            for b in range(n):
                z=off+b
                if(bits[z//6]>>(5-z%6))&1:adj[b].append(c)
        B=cycle_B(adj);ok,C,nodes,h=fixed_C(adj,B);tested+=1
        if not ok:
            bad={'graph6':line,'adjacency':adj,'n':n,'t':len(adj[0]),'B':B,'nodes_exhausted':nodes,'profiles':h,'claim_disproved':'this fixed cycle coloring B always has concentrated C completion','not_a_negative_graph':True};break
        if tested>=a.limit:break
Path(a.output).write_text(json.dumps({'tested':tested,'fixed_B_counterexample':bad,'all_degree_theorem_proved':False},indent=2))
print(json.dumps({'tested':tested,'fixed_B_counterexample_found':bad is not None,'not_a_negative_graph':True}))
