"""Check every final SAT matrix directly and summarize all bounded solver outcomes."""
from collections import Counter
from pathlib import Path
import hashlib
import json
from analyze_counterexample import check

ROOT=Path(__file__).resolve().parent

def main():
    d1=json.loads((ROOT/'cp_final_d1.json').read_text(encoding='utf-8'))
    d2=json.loads((ROOT/'cp_final_d2.json').read_text(encoding='utf-8'))
    assert len(d1['records'])==len(d2['records'])==20
    counts1=Counter(x['meaning'] for x in d1['records'])
    counts2=Counter(x['meaning'] for x in d2['records'])
    assert counts1=={'UNSAT':18,'SAT':2} and counts2=={'UNSAT':20}
    for record in d1['records']:
        if record['meaning']=='SAT':
            certificate=check(record)
            assert certificate['neighbors_checked']==2499
            assert len(certificate['cordial_witnesses'])==4
    validation=json.loads((ROOT/'model_validation.json').read_text(encoding='utf-8'))
    assert validation['status']=='PASS' and validation['counts']['cases']==40
    assert validation['counts']['positive_controls']==1
    mean=json.loads((ROOT/'mean_gap_checks.json').read_text(encoding='utf-8'))
    assert mean['status']=='PASS' and mean['parameter_cases_checked']==22473
    canonical=json.loads((ROOT/'counterexample_certificates.json').read_text(encoding='utf-8'))['canonical']
    assert canonical['h']==20 and canonical['hstar']==21 and canonical['phi_initial']==172
    assert canonical['two_step_escape']['first']['phi']==144
    assert canonical['two_step_escape']['second']['h']==21
    report=(ROOT/'report_fa.md').read_text(encoding='utf-8')
    assert all(text in report for text in ('نادرست است','۳۸ UNSAT','دو SAT','۲٬۴۹۹','t=5'))
    paths=['cp_final_d1.json','cp_final_d2.json','counterexample_certificates.json',
           'model_validation.json','mean_gap_checks.json','report_fa.md']
    result={'status':'PASS','d1':dict(counts1),'d2':dict(counts2),
            'validated_sat_cases':2,'canonical_neighbors':2499,
            'sha256':{name:hashlib.sha256((ROOT/name).read_bytes()).hexdigest() for name in paths}}
    (ROOT/'final_quality.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps({key:value for key,value in result.items() if key!='sha256'}))

if __name__=='__main__':main()
