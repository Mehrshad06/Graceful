"""Generate bounded exhaustive states and thousands of regular graph inputs."""
from collections import Counter
from pathlib import Path
import csv
import json
import subprocess
import sys

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'general_t_attack'))
from search import circulant, fixtures, mask,union
from verify import row_target
sys.path.insert(0,str(ROOT.parent/'variance_general_t'))
from experiments import random_regular, RNG

def run():
    RNG.seed(2026123103)
    records=[];payload=[]
    def add(name,rows,mode=0,repeats=128):
        n=len(rows);t=rows[0].bit_count()
        if not(6<=n<=18 and t<=n//2):return
        row,p,r,h=row_target(n,t)
        item={'id':len(records),'name':name,'rows':rows,'n':n,'t':t,'row':row,'p':p,'r':r,'hstar':h,'mode':mode,'repeats':repeats}
        records.append(item)
        payload.append(' '.join(map(str,[item['id'],n,t,p,r,h,mode,repeats,*rows])))
    for name,rows in fixtures():add(name,rows,1 if len(rows)<=10 else 0,512)
    for n in range(6,19):
        for t in range(1,n//2+1):
            add(f'circulant_{n}_{t}',circulant(n,range(t)),1 if n<=10 else 0,256)
            if n%t==0:
                add(f'complete_blocks_{n}_{t}',union([circulant(t,range(t))]*(n//t)),1 if n<=10 else 0,512)
            for rep in range(36):
                add(f'random_{n}_{t}_{rep}',random_regular(n,t),1 if n<=8 and rep<4 else 0)
    previous=json.loads((ROOT.parent/'revised_paper_v3/verification/independent_review.json').read_text(encoding='utf-8'))
    for item in previous['results']:
        if item['name'].startswith('representative_'):
            add('quartic_'+item['name'],[mask(row) for row in item['rows']],1)
    (ROOT/'inputs.json').write_text(json.dumps({'seeds':[2026123102,2026123103],'records':records},indent=2),encoding='utf-8')
    with (ROOT/'local_results.csv').open('w',encoding='utf-8',newline='') as stream:
        subprocess.run([str(ROOT/'swap_engine.exe')],input='\n'.join(payload)+'\n',text=True,stdout=stream,check=True)
    summary()

def summary():
    records=json.loads((ROOT/'inputs.json').read_text(encoding='utf-8'))['records']
    lines=list(csv.DictReader((ROOT/'local_results.csv').open()))
    assert len(records)==len(lines)
    totals=Counter();traps=[]
    for item,line in zip(records,lines):
        line={key:int(value) for key,value in line.items()}
        assert item['id']==line['id']
        totals['graphs']+=1
        totals['random_graphs']+=item['name'].startswith('random_')
        totals['exhaustive_state_graphs']+=line['mode']==1
        for key in ('starts','descent_steps','locked_states','target_states','single_locked'):totals[key]+=line[key]
        if line['locked_states']:traps.append({**item,**line})
    report={'status':'PASS','counts':dict(totals),'traps':traps,
            'scope':'Mode 1 enumerates all S,T for the specified graph. Mode 0 is sampled strict descent.'}
    (ROOT/'stress_summary.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print(json.dumps({key:value for key,value in report.items() if key!='traps'}),flush=True)

def rerun():
    records=json.loads((ROOT/'inputs.json').read_text(encoding='utf-8'))['records']
    payload=[' '.join(map(str,[x['id'],x['n'],x['t'],x['p'],x['r'],x['hstar'],x['mode'],x['repeats'],*x['rows']])) for x in records]
    with (ROOT/'local_results.csv').open('w',encoding='utf-8',newline='') as stream:
        subprocess.run([str(ROOT/'swap_engine.exe')],input='\n'.join(payload)+'\n',text=True,stdout=stream,check=True)
    summary()

if __name__=='__main__':
    if '--rerun' in sys.argv:rerun()
    else:run()
