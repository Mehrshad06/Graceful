"""Exhaustive quartic construction check on every labeled n=6 connector."""
from collections import Counter
from pathlib import Path
import hashlib
import json
from search import complement
from quartic_construct import construct
from verify import recount, recover
from verify_quartic import small_all

def main():
    counts=Counter()
    digest=hashlib.sha256()
    for rows in small_all(6):
        chosen,branch=construct(rows)
        selected=recover([(row&chosen).bit_count() for row in rows],3,6)
        assert selected is not None
        for m,k in ((2,2),(1,2),(1,1),(2,1)):
            assert recount(complement(rows),selected,chosen,m,k) is not None
            counts['direct_complement_witnesses']+=1
        counts[branch]+=1
        counts['graphs']+=1
        digest.update(bytes(rows+[selected,chosen]))
    assert counts['graphs']==67950
    result={'status':'PASS','n':6,'t_H':4,'t_G':2,'counts':dict(counts),
            'ordered_witness_sha256':digest.hexdigest()}
    Path(__file__).with_name('quartic_n6.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps(result))

if __name__=='__main__': main()
