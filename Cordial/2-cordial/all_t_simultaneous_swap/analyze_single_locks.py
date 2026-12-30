"""Certify recorded single-side traps and the simultaneous moves escaping them."""
from collections import Counter
from pathlib import Path
import csv
import json
from local_search import neighbors,mask
from verify_math import hcount

ROOT=Path(__file__).resolve().parent

def main():
    inputs=json.loads((ROOT/'inputs.json').read_text(encoding='utf-8'))['records']
    lines=list(csv.DictReader((ROOT/'local_results.csv').open()))
    records=[]
    for item,line in zip(inputs,lines):
        if not int(line['single_locked']):continue
        S,T,h=int(line['single_S']),int(line['single_T']),int(line['single_h'])
        rows=item['rows'];n=item['n'];target=item['hstar'];distance=abs(h-target)
        assert hcount(rows,S,T)==h and distance>0
        singles=[];doubles=[]
        for a,b,change,kind in neighbors(rows,S,T):
            if kind[0] in ('B','C'):
                assert abs(h+change-target)>=distance
                singles.append(change)
            elif abs(h+change-target)<distance:
                assert hcount(rows,a,b)==h+change
                doubles.append({'S':a,'T':b,'change':change,'move':kind,'h':h+change})
        assert doubles
        rb=[(row&T).bit_count() for row in rows]
        sc=[sum(row>>j&1 for i,row in enumerate(rows) if S>>i&1) for j in range(n)]
        records.append({**item,'S':S,'T':T,'h':h,'distance':distance,'row_counts':rb,
                        'column_counts':sc,'single_delta_histogram':dict(Counter(singles)),
                        'first_improving_simultaneous':doubles[0],'improving_simultaneous_moves':len(doubles)})
    records.sort(key=lambda x:(x['n'],x['t'],x['h']>x['hstar'],x['name']))
    smallest=records[0]
    # Find the smallest recorded low-side example, for which both mean inequalities are positive.
    low=next((x for x in records if x['h']<x['hstar']),None)
    result={'status':'PASS','single_lock_graphs':len(records),'smallest_recorded':smallest,
            'smallest_recorded_low_side':low,'certificates':records}
    (ROOT/'single_lock_certificates.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps({key:value for key,value in result.items() if key!='certificates'}),flush=True)

if __name__=='__main__':main()
