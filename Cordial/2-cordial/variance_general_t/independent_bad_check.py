"""Recount explicit bad minimizers and successful equal-potential swaps in Python."""
from fractions import Fraction
from itertools import combinations
from pathlib import Path
import json
import sys

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'general_t_attack'))
from verify import recover, spectrum

def main():
    data=json.loads((ROOT/'verification.json').read_text(encoding='utf-8'))
    cases=[]
    for bad in data['bad_examples']:
        rows=bad['rows'];n=bad['n'];p=bad['p'];r=bad['r'];h=bad['h']
        chosen=bad['first_bad'];weights=bad['weights']
        before=spectrum(weights)[p]
        assert h not in before
        repairs=[]
        for c in range(n):
            if not chosen>>c&1:continue
            for d in range(n):
                if chosen>>d&1:continue
                other=chosen^(1<<c)^(1<<d)
                other_weights=[(row&other).bit_count() for row in rows]
                phi=sum(x*x for x in other_weights)
                assert phi>=bad['min_phi']
                if phi!=bad['min_phi']:continue
                selected=recover(other_weights,p,h)
                if selected is None:continue
                assert selected.bit_count()==p
                actual=sum((rows[i]&other).bit_count() for i in range(n) if selected>>i&1)
                assert actual==h
                repairs.append({'out':c,'in':d,'T':other,'weights':other_weights,'S':selected,
                                'h_direct':actual,'phi':phi})
        assert repairs
        cases.append({'name':bad['name'],'n':n,'t':bad['t'],'rows':rows,'T':chosen,
                      'weights':weights,'p':p,'h':h,'phi':bad['min_phi'],
                      'attainable_sums':sorted(before),'equal_potential_repairs':repairs})
    # Check every reported abstract obstruction using a second subset enumeration when small.
    numeric=json.loads((ROOT/'vector_results.json').read_text(encoding='utf-8'))['obstructions']
    verified=0
    for case in numeric:
        values=[i for i,count in enumerate(case['histogram']) for _ in range(count)]
        assert len(values)==case['n'] and sum(values)==case['r']*case['t']
        assert sum(x*x for x in values)==case['phi']<=Fraction(case['bound_phi'])
        assert case['h'] not in spectrum(values)[case['p']]
        if case['n']<=14:
            sums={sum(values[i] for i in choice) for choice in combinations(range(len(values)),case['p'])}
            assert case['h'] not in sums
        verified+=1
    result={'status':'PASS','bad_graphs_independently_repaired':len(cases),
            'numeric_obstructions_independently_checked':verified,'cases':cases}
    (ROOT/'bad_certificates.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps({key:value for key,value in result.items() if key!='cases'}))

if __name__=='__main__':main()
