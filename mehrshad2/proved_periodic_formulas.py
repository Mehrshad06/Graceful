"""Search-free formulas from frozen, exactly checked finite certificates."""
import json
from pathlib import Path
from periodic_prefix import certify,construct as prefix_construct
from periodic_multi import certify as multi_certify,construct as multi_construct
from connected_one_outer import construct as one_outer
ROOT=Path(__file__).resolve().parent
class UnprovedCase(ValueError):pass
def catalog():return json.loads((ROOT/'results'/'proved_periodic_catalog.json').read_text(encoding='utf-8'))
def reverse_components(layers,parts):
    A,B,C,D=layers;bo=[];co=[];off=0
    for size in parts:
        bo.extend(C[off+(-i)%size] for i in range(size))
        co.extend(B[off+(-i)%size] for i in range(size));off+=size
    return [D,bo,co,A]
def construct(m,k,parts):
    if m<1 or k<1 or list(parts)!=sorted(parts):raise ValueError('positive outer sizes and sorted half-lengths required')
    if len(parts)==1 and min(m,k)==1:
        return one_outer(m,parts[0]) if k==1 else reverse_components(one_outer(k,parts[0]),parts)
    for c in catalog():
        if c['parts']!=list(parts):continue
        build=multi_construct if 'D_offsets' in c else prefix_construct
        for mm,kk,rev in [(m,k,False),(k,m,True)]:
            try:L=build(c,mm,kk)
            except ValueError:continue
            return reverse_components(L,parts) if rev else L
    raise UnprovedCase('No applicable formula in this catalog; not a nongracefulness claim.')
