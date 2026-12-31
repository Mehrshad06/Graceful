"""Verify delivered outcomes without upgrading any UNKNOWN result."""
from pathlib import Path
import hashlib
import json

ROOT=Path(__file__).resolve().parent

def main():
    summary=json.loads((ROOT/'summary_results.json').read_text(encoding='utf-8'))
    assert summary['status']=='PASS'
    rows={(x['n'],x['t']):x for x in summary['table']}
    for pair in ((14,6),(12,6),(14,5),(15,6)):
        assert rows[pair]['full_low']['status']==rows[pair]['full_high']['status']=='UNSAT'
    assert rows[16,6]['full_low']['status']==rows[16,6]['full_high']['status']=='UNKNOWN'
    assert rows[15,6]['weak_low']['status']==rows[16,6]['weak_low']['status']=='UNKNOWN'
    witness=json.loads((ROOT/'witness_checks.json').read_text(encoding='utf-8'))
    assert witness['status']=='PASS' and not witness['sat_checks']
    old=witness['old_trap']
    assert old['phiR']==old['phiC']==172 and old['psi']==344
    assert len(old['neutral_negative'])==800 and len(old['lex_improvements'])==1080
    assert all(x['delta_psi']==-40 for x in old['neutral_negative'])
    assert any(x['move']==['B',0,7] and x['psi']==332 for x in old['lex_improvements'])
    validation=json.loads((ROOT/'model_validation.json').read_text(encoding='utf-8'))
    assert validation['status']=='PASS' and validation['counts']=={'cases':40,'matrix_recounts':9144}
    controls=validation['fixed_old_trap_controls']
    assert controls[0]['status']=='OPTIMAL' and all(x['status']=='INFEASIBLE' for x in controls[1:])
    paths=['report_fa.md','summary_results.json','model_validation.json','witness_checks.json']
    result={'status':'PASS','full_model_unsat_parameter_pairs':4,'full_model_unknown_parameter_pairs':1,
            'lexicographic_sat_witnesses_found':0,'universal_claim':'UNPROVED',
            'sha256':{name:hashlib.sha256((ROOT/name).read_bytes()).hexdigest() for name in paths}}
    (ROOT/'final_quality.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps(result))

if __name__=='__main__':main()
