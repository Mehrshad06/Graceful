"""Closed formula for the reported friend case; independent edge checks."""
import json
from pathlib import Path
from general_t2 import verify
def construct(w):
 if type(w)!=int or w<1:raise ValueError('integer w>=1 required')
 n=4*w+2
 C=[12*w+6-i if i<=w else 8*w+4-i if i<=3*w+1 else 16*w+8-i for i in range(n)]
 return [[4*n],list(range(n)),C,[5*w+2]]
def main():
 checks=0
 for w in list(range(1,251))+[500,1000]:
  L=construct(w);assert verify(1,1,[4*w+2],sum(L,[]));checks+=1
 p=Path(__file__).resolve().parent/'results'/'friend_case_formula_validation.json'
 p.write_text(json.dumps(dict(checks=checks,failures=0,scope='single-cycle core; w>=1 proved by explicit interval partition',example_w1=construct(1)),indent=2))
 print(checks,'checks passed')
if __name__=='__main__':main()
