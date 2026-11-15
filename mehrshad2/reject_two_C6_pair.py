# Finite transparent rejection of the normalized (1,2)-core-pair template
# for G=C6 union C6. Component swapping and cycle automorphisms reduce gamma
# to the ten 3-subsets containing 0; beta is enumerated completely.
from pathlib import Path
from itertools import combinations,permutations
import json
from replication import core_pair_check
root=Path(__file__).resolve().parent;rows=[]
for subset in combinations(range(1,6),2):
 first=(0,)+subset;rest=tuple(x for x in range(6) if x not in first);g=first+rest;hits=0;partial=0
 for b in permutations(range(6)):
  vals=[]
  for off in [0,3]:
   for i in range(3):
    for j in [i,(i+1)%3]:vals.append(2*g[off+j]-b[off+i])
  if len(set(vals))==12:partial+=1
  if sorted(vals)==list(range(-3,9)):hits+=1
 rows.append({'gamma_first_component':first,'beta_permutations':720,'all_edge_values_distinct':partial,'normalized_core_pair_count':hits})
assert all(x['normalized_core_pair_count']==0 for x in rows)
(root/'results'/'two_C6_core_pair_exhaustive.json').write_text(json.dumps({'cases':rows,'total_beta_checks':7200,'conclusion':'No normalized (1,2) core pair exists for C6+C6. This does NOT assert Ala is non-graceful.','justification':'Each C6 permits every permutation of its three C vertices via side-preserving automorphisms, with the corresponding B permutation. Swap the two components so gamma=0 is in the first; sort the C labels within each. The ten remaining gamma subsets and all beta permutations exhaust the template.'},indent=2),encoding='utf-8')
print(json.dumps(rows,indent=2))
