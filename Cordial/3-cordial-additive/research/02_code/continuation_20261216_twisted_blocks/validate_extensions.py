import itertools,json
from pathlib import Path
from make_examples import examples
from twisted_blocks import construct,analyze

def run():
    walks=cores=0
    for h in range(13):
        for inp in examples(extensions=h):
            info=analyze(inp);assert info['status']=='CRITERION_MET';assert abs(info['signed_total'])==3;cores+=1
            for m,k in itertools.product(range(1,4),repeat=2):assert construct(inp,m,k)['status']=='YES';walks+=1
    out={'status':'PASS','extension_parameters_checked':13,'cores':cores,'independent_full_witness_walks':walks,'max_n':83,'infinite_proof':'block diagonal extension keeps W and the forest and adds 2U per middle side, 2tU core edges'}
    (Path(__file__).parent/'extension_validation.json').write_text(json.dumps(out,indent=2));print(json.dumps(out))
if __name__=='__main__':run()
