"""Ensure symbolic-regression output cannot bypass exact domains."""
import json
from pathlib import Path
from affine_strip_certificate import certify,construct
ROOT=Path(__file__).resolve().parent
def main():
 c=dict(parts=[3,3],step=3,A=[[6,18]],B=[[0,b] for b in [0,2,4,1,3,5]],C=[[3,7],[6,12],[6,10],[3,6],[3,5],[6,14]],D=[],streams=[dict(start=[0,7],length=[1,0])])
 rejected=[]
 for value in [0,-1,1.0]:
  try:construct(c,value)
  except ValueError:rejected.append('parameter '+str(value))
  else:raise AssertionError(value)
 for name,edit in [('float coefficient',lambda x:x['C'][0].__setitem__(0,3.0)),('empty A',lambda x:x.__setitem__('A',[])),('noninteger partition',lambda x:x.__setitem__('parts',[3.0,3]))]:
  d=json.loads(json.dumps(c));edit(d)
  try:certify(d)
  except ValueError:rejected.append(name)
  else:raise AssertionError(name)
 out=dict(rejected=rejected,failures=0)
 (ROOT/'results'/'symbolic_proof_gate_validation.json').write_text(json.dumps(out,indent=2));print(out)
if __name__=='__main__':main()
