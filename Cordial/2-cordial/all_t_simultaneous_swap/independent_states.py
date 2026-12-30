"""Independent Python recount of complete local-neighborhood state spaces."""
from itertools import combinations
from pathlib import Path
import csv
import json
from local_search import mask,neighbors
from verify_math import hcount

ROOT=Path(__file__).resolve().parent

def main():
    inputs=json.loads((ROOT/'inputs.json').read_text(encoding='utf-8'))['records']
    engine={int(x['id']):x for x in csv.DictReader((ROOT/'local_results.csv').open())}
    chosen=[x for x in inputs if x['mode']==1 and x['n']<=7][:10]
    extra=next(x for x in inputs if x['name']=='random_7_3_1')
    if extra not in chosen:chosen.append(extra)
    records=[]
    for item in chosen:
        rows=item['rows'];n=item['n'];target=item['hstar'];total=locked=hits=0
        for left in combinations(range(n),item['p']):
            S=mask(left)
            for right in combinations(range(n),item['r']):
                T=mask(right);h=hcount(rows,S,T);total+=1
                if h==target:hits+=1;continue
                possible=False
                for newS,newT,change,kind in neighbors(rows,S,T):
                    actual=hcount(rows,newS,newT)
                    assert actual==h+change
                    if abs(actual-target)<abs(h-target):possible=True;break
                if not possible:locked+=1
        expected=engine[item['id']]
        assert total==int(expected['starts']) and hits==int(expected['target_states'])
        assert locked==int(expected['locked_states'])==0
        records.append({'id':item['id'],'n':n,'t':item['t'],'pairs':total,'target_pairs':hits,'local_traps':locked})
    output={'status':'PASS','graphs':len(records),'pairs':sum(x['pairs'] for x in records),'records':records}
    (ROOT/'independent_states.json').write_text(json.dumps(output,indent=2),encoding='utf-8')
    print(json.dumps({key:value for key,value in output.items() if key!='records'}))

if __name__=='__main__':main()
