"""Conservative aggregation: never turn a timeout into an infeasibility result."""
from collections import Counter
from pathlib import Path
import json

ROOT=Path(__file__).resolve().parent
CASES=[(14,6),(12,6),(14,5),(15,6),(16,6)]

def main():
    runs=[]
    for path in ROOT.glob('*.json'):
        value=json.loads(path.read_text(encoding='utf-8'))
        if not isinstance(value,dict) or 'records' not in value:continue
        for item in value['records']:
            if 'meaning' in item and 'full_equal_distance' in item:
                runs.append({'file':path.name,**item})
    table=[]
    for n,t in CASES:
        row={'n':n,'t':t}
        for full in (False,True):
            for sign in (1,-1):
                key=('full' if full else 'weak')+('_low' if sign==1 else '_high')
                candidates=[x for x in runs if x['n']==n and x['t']==t and
                            (not x['full_equal_distance'] or full) and
                            (x['sign']==sign or n%2==0)]
                unsat=next((x for x in candidates if x['meaning']=='UNSAT'),None)
                sat=next((x for x in candidates if x['meaning']=='SAT' and x['full_equal_distance']==full and x.get('simultaneous_energy')),None)
                assert not(sat and unsat)
                if unsat:row[key]={'status':'UNSAT','source':unsat['file'],
                                  'opposite_side_symmetry':unsat['sign']!=sign,
                                  'stronger_than_needed':not unsat.get('simultaneous_energy')}
                elif sat:row[key]={'status':'SAT','source':sat['file']}
                else:row[key]={'status':'UNKNOWN','reason':'No completed feasible or infeasible solve in the recorded budgets.'}
        table.append(row)
    result={'status':'PASS','table':table,'run_count':len(runs),'raw_status_counts':dict(Counter(x['meaning'] for x in runs)),
            'scope':'Weak controls only delta_h=0. Full controls every move preserving absolute distance. Symmetry on even n is justified separately.'}
    (ROOT/'summary_results.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps(result))

if __name__=='__main__':main()
