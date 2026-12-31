"""Enumerate necessary row-count profiles, without claiming their realizability."""
from itertools import combinations_with_replacement
from collections import Counter
from pathlib import Path
import json

ROOT=Path(__file__).resolve().parent

def main():
    n=14;t=6;p=r=7;h=20
    choices=list(combinations_with_replacement(range(t+1),7))
    left=[x for x in choices if sum(x)==h]
    right=[x for x in choices if sum(x)==r*t-h]
    pairs=[]
    for a in left:
        for b in right:
            if any(y-x==1 for x in a for y in b):continue
            phi=sum(x*x for x in a+b)
            pairs.append({'inside':a,'outside':b,'phi':phi})
    result={'n':n,'t':t,'h':h,'profiles':pairs,'phi_counts':dict(Counter(x['phi'] for x in pairs))}
    (ROOT/'count_profiles.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print('profiles',len(pairs),'phi',dict(sorted(Counter(x['phi'] for x in pairs).items())))

if __name__=='__main__':main()
