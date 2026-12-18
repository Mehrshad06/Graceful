"""Run the constructive theorem on an existing graph6 list and independently verify it."""
import argparse,gzip,hashlib,json,time
from pathlib import Path
from cubic_constructor import construct
from verify_cubic import verify
p=argparse.ArgumentParser();p.add_argument('input');p.add_argument('output');p.add_argument('--limit',type=int);a=p.parse_args()
source=Path(a.input);start=time.perf_counter();count=0;cases={};examples={}
opener=gzip.open if source.suffix=='.gz' else open
with opener(source,'rt',encoding='ascii') as f:
    for line in f:
        line=line.strip()
        if not line:continue
        N=ord(line[0])-63
        if not 6<=N<=62 or N%2:raise ValueError('short balanced bipartite graph6 required')
        n=N//2;data=[ord(x)-63 for x in line[1:]];adj=[[]for _ in range(n)]
        for c in range(n):
            j=n+c;offset=j*(j-1)//2
            for b in range(n):
                bit=offset+b
                if (data[bit//6]>>(5-bit%6))&1:adj[b].append(c)
        witness=construct(adj);verify(adj,witness);count+=1
        case=witness['root_case'];cases[case]=cases.get(case,0)+1
        if case not in examples:examples[case]={'graph6':line,'adjacency':adj,'witness':witness}
        if count%50000==0:print(f'constructed_and_independently_checked={count}',flush=True)
        if a.limit and count>=a.limit:break
report={'status':'PASS','input':str(source),'source_sha256':hashlib.sha256(source.read_bytes()).hexdigest(),'cores_constructed_and_independently_checked':count,'root_cases':cases,'seconds':time.perf_counter()-start,'method':'matching + cycle coloring + root cancellation; no vertex-label search','examples':examples}
Path(a.output).write_text(json.dumps(report,indent=2),encoding='utf8');print(json.dumps({k:v for k,v in report.items() if k!='examples'}))
