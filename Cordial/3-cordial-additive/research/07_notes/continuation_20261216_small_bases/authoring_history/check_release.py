from pathlib import Path
import ast,json,sys,hashlib
W=Path(__file__).resolve().parent
sys.path.insert(0,str(W))
from solve_core import construct
from quartic_family import family,compose
from exact_ala import verify
from verify_all_outer import check

def run():
    syntax=[]
    for f in W.glob('*.py'):ast.parse(f.read_text(encoding='utf-8-sig'));syntax.append(f.name)
    walks=0
    for n,S in [(1,[0]),(2,[0]),(11,list(range(4))),(11,[0,2,5,8]),(13,[0,1,5,8])]:
        adj=[[(i+d)%n for d in S]for i in range(n)]
        for inp in [{'n':n,'offsets':S},{'adjacency':adj}]:
            for m,k in [(1,1),(2,3),(10,11)]:
                out=construct(inp,m,k);assert out['status']=='YES';verify(adj,out['witness']);walks+=1
    for q in [2,3,4,11]:
        for comp in [False,True]:
            inp=family(q,comp)
            out=construct(inp,2,3);assert out['status']=='YES';verify(inp['adjacency'],out['witness']);walks+=1
    # Ordinary input must reach the previous constructors, not be assumed cyclic.
    inp=json.loads((W/'fixed_B_obstructions.json').read_text())[0]['input']
    out=construct(inp,1,1);assert out['status']=='YES';verify(inp['adjacency'],out['witness']);walks+=1
    for name in ['circulant_samples.json','periodic_samples.json']:
        for row in json.loads((W/name).read_text()):
            i=row['input'];adj=i.get('adjacency')or[[(j+d)%i['n']for d in i['offsets']]for j in range(i['n'])]
            verify(adj,row['output']['witness']);walks+=1
    row=json.loads((W/'cyclic_n11_simple_example.json').read_text());verify(row['input']['adjacency'],row['output']['witness']);walks+=1
    for row in json.loads((W/'fixed_B_obstructions.json').read_text()):
        assert row['fixed_B_check']['not_a_negative_graph'];check(row['positive_all_outer_certificate'])
    composed=compose([2,3,4,5,7],2,3);verify(composed['input']['adjacency'],composed['output']['witness']);walks+=1
    (W/'composition_sample.json').write_text(json.dumps(composed,indent=2))
    report={'status':'PASS','python_syntax_files':syntax,'additional_witness_walks':walks,'fixed_B_positive_certificates_checked':3,'scope':'all-cyclic theorem and explicit periodic family, not every regular core'}
    (W/'release_validation.json').write_text(json.dumps(report,indent=2));print(json.dumps(report))
if __name__=='__main__':run()
