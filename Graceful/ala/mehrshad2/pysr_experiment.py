"""A controlled PySR experiment: recover an already proved R-branch first.
--prepare needs only stdlib. --train needs a separate local PySR+Julia environment.
It does NOT discover a new theorem, and it does NOT use random witnesses as targets.
"""
from pathlib import Path
import argparse,csv,json
from audit_t2 import R,verify
ROOT=Path(__file__).resolve().parent

def prepare():
 rows=[]
 for n in range(6,63,4):
  h=(n-2)//4;r=n//2
  for m in [1,2,5]:
   for k in [1,2,3,7,11]:
    L=R(m,n,k);assert verify(m,n,k,L) is None
    for j in range(h+1,h+r+1):
     rows.append({'m':m,'n':n,'k':k,'j':j,'nk':n*k,'label':L[2][j],'split':'train' if n<=30 and k<=7 else 'holdout'})
 out=ROOT/'pysr_data';out.mkdir(exist_ok=True)
 with (out/'R_low_branch.csv').open('w',newline='',encoding='utf-8') as f:
  w=csv.DictWriter(f,fieldnames=rows[0].keys());w.writeheader();w.writerows(rows)
 meta={'rows':len(rows),'features':['n','nk','j'],'known_target':'(nk+3*n)/2-j','purpose':'pipeline calibration on known R family, not new discovery','split':'hold out whole n/k parameter values; never random vertex rows','pysr_executed':False}
 (out/'experiment.json').write_text(json.dumps(meta,indent=2),encoding='utf-8')
 print(json.dumps(meta,indent=2));return rows

def train(rows):
 import numpy as np
 from pysr import PySRRegressor
 trainrows=[r for r in rows if r['split']=='train'];hold=[r for r in rows if r['split']=='holdout']
 names=['n','nk','j']
 X=np.array([[r[x] for x in names] for r in trainrows],dtype=np.float64);y=np.array([r['label'] for r in trainrows],dtype=np.float64)
 model=PySRRegressor(niterations=100,populations=12,maxsize=15,binary_operators=['+','-','*'],unary_operators=[],model_selection='accuracy',precision=64,output_directory=str(ROOT/'pysr_data'/'runs'),run_id='R_low_calibration',elementwise_loss='loss(p, y) = (p-y)^2')
 model.fit(X,y,variable_names=names)
 pred=model.predict(np.array([[r[x] for x in names] for r in hold],dtype=np.float64))
 result={'pysr_executed':True,'expression':str(model.sympy()),'holdout_max_abs_error':float(np.max(np.abs(pred-np.array([r['label'] for r in hold])))),'warning':'Numeric agreement must be converted to exact rational algebra and full graph verification. Do not round predictions to declare gracefulness.'}
 (ROOT/'pysr_data'/'training_result.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps(result,indent=2))
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--train',action='store_true');args=p.parse_args();rows=prepare()
 if args.train:train(rows)

