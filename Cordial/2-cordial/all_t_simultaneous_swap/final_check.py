"""Check saved results and re-enumerate the finite certificates used in this task."""
from collections import Counter
from pathlib import Path
import hashlib
import json
from small_quintic import finite_lemma

ROOT=Path(__file__).resolve().parent

def main():
    names=['stress_summary.json','math_checks.json','independent_states.json',
           'single_lock_certificates.json','small_quintic_lemma.json','quintic_results.json']
    records={name:json.loads((ROOT/name).read_text(encoding='utf-8')) for name in names}
    assert all(record['status']=='PASS' for record in records.values())
    counts=records['stress_summary.json']['counts']
    assert counts['graphs']==3204 and counts['random_graphs']==2700
    assert counts['exhaustive_state_graphs']==157 and counts['locked_states']==0
    assert records['small_quintic_lemma.json']['cases']==finite_lemma()
    quintic=records['quintic_results.json']
    assert quintic['counts']['graphs']==2080
    assert quintic['counts']['quintic_witnesses']==quintic['counts']['complement_witnesses']==7280
    assert quintic['forced_algorithm_branch'] and len(quintic['forced_design_repairs'])==30
    assert 'forced_decreasing_phi_repair' in quintic
    synth=json.loads((ROOT/'synthesis_results.json').read_text(encoding='utf-8'))['records']
    solver_counts=Counter(item['solver_status'] for item in synth)
    assert len(synth)==68 and solver_counts=={1:56,2:12}
    report=(ROOT/'report_fa.md').read_text(encoding='utf-8')
    assert all(value in report for value in ('۳٬۲۰۴','۲٬۷۰۰','۲٬۰۸۰','۷٬۲۸۰','n≤11','۵۶'))
    result={'status':'PASS','local_search_counts':counts,'quintic_counts':quintic['counts'],
            'synthesis_outcomes':dict(solver_counts),
            'sha256':{name:hashlib.sha256((ROOT/name).read_bytes()).hexdigest()
                      for name in names+['synthesis_results.json','report_fa.md','proof_small_orders_fa.md']}}
    (ROOT/'final_quality.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps({key:value for key,value in result.items() if key!='sha256'}))

if __name__=='__main__':main()
