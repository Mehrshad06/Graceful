"""Local PySR discovery with residue split and exact post-fit proof gate."""
from pathlib import Path
import os,sys,json,traceback
ROOT=Path(__file__).resolve().parent
runtime=ROOT/'pysr_runtime';runtime.mkdir(exist_ok=True)
(runtime/'tmp').mkdir(exist_ok=True)
for key in ['TEMP','TMP','TMPDIR']:os.environ[key]=str(runtime/'tmp')
sys.path.insert(0,str(runtime/'python'))
os.environ['JULIA_DEPOT_PATH']=str(runtime/'runtime_cache')+os.pathsep+str(runtime/'julia_depot')+os.pathsep
os.environ['GRACEFUL_SKIP_REPL_WORKLOAD']='1'
os.environ['PYTHON_JULIAPKG_PROJECT']=str(runtime/'julia_project')
os.environ['JULIA_NUM_THREADS']='1'
os.environ['JULIA_NUM_PRECOMPILE_TASKS']='2'
os.environ['PYTHONDONTWRITEBYTECODE']='1'
os.environ['JULIA_PKG_PRECOMPILE_AUTO']='0'
_julia_exe=runtime/'julia_project'/'pyjuliapkg'/'install'/'bin'/'julia.exe'
if _julia_exe.exists() and (runtime/'julia_project'/'Manifest.toml').exists():
 os.environ['PYTHON_JULIACALL_EXE']=str(_julia_exe)
 os.environ['PYTHON_JULIACALL_PROJECT']=str(runtime/'julia_project')
 os.environ['PYTHON_JULIACALL_COMPILED_MODULES']='yes'
 os.environ['PYTHON_JULIACALL_OPTIMIZE']='2'
 os.environ['JULIA_PYTHONCALL_EXE']=sys.executable
 print('Using installed Julia and resolved project directly',flush=True)
def main():
 (ROOT/'results'/'pysr_research_status.json').write_text(json.dumps(dict(status='BOOTSTRAPPING_JULIA',log='results/pysr_run.log'),indent=2))
 import numpy as np
 import sympy as sp
 from audit_t2 import R
 from general_t2 import verify
 X=[];y=[]
 for n in range(6,31,4):
  h=(n-2)//4;r=n//2
  for k in range(1,9):
   L=R(1,n,k)
   for i in range(h+1,h+r+1):X.append([n,k,i]);y.append(L[2][i])
 import csv
 with (ROOT/'results'/'pysr_training_R_low.csv').open('w',newline='') as f:
  writer=csv.writer(f);writer.writerow(['n','k','i','label']);writer.writerows([*xx,yy] for xx,yy in zip(X,y))
 print('Prepared',len(y),'exact training rows; loading Julia/PySR',flush=True)
 import faulthandler
 faulthandler.dump_traceback_later(90,repeat=True)
 from pysr import PySRRegressor
 faulthandler.cancel_dump_traceback_later()
 print('Julia/PySR ready; starting symbolic regression',flush=True)
 from juliacall import Main as jl,convert as jlconvert
 try:jlconvert(jl.Array,[])
 except Exception as conversion_error:
  jl.graceful_error=conversion_error.exception
  message=str(jl.seval('sprint(showerror, graceful_error)'))
  print('CONVERSION_DIAGNOSTIC:',message,flush=True)
  raise RuntimeError('Julia array conversion failed: '+message) from conversion_error
 model=PySRRegressor(niterations=80,populations=8,population_size=40,maxsize=17,binary_operators=['+','-','*','/'],unary_operators=[],timeout_in_seconds=180,parallelism='serial',deterministic=True,random_state=42,progress=False,verbosity=0,output_directory=str(ROOT/'results'/'pysr_runs'),run_id='R_low_mod4_control')
 model.fit(np.array(X,dtype=float),np.array(y,dtype=float),variable_names=['n','k','i'])
 n,k,i=sp.symbols('n k i');expected=n*(k+3)/2-i
 equations=[]
 for idx,row in model.equations_.iterrows():
  expr=model.sympy(index=idx);delta=sp.simplify(expr-expected)
  equations.append(dict(expression=str(expr),loss=float(row['loss']),complexity=int(row['complexity']),exact_identity=delta==0))
 checks=0
 for nn in [34,38,62,102]:
  for kk in [1,11,31]:assert verify(7,kk,[nn],sum(R(7,nn,kk),[]));checks+=1
 out=dict(status='COMPLETED',training_rows=len(y),split='n=2 mod4; connected core; C low branch',equations=equations,exact_formula=str(expected),extrapolation_graph_checks=checks,scope='Known proved-family control. Formula recovery is not a new theorem or classification. No negative labels from failed searches.')
 (ROOT/'results'/'pysr_research_status.json').write_text(json.dumps(out,indent=2),encoding='utf-8');print(json.dumps(out,indent=2),flush=True)
if __name__=='__main__':
 try:main()
 except Exception as e:
  try:message=str(e)
  except Exception:
   try:
    from juliacall import Main as jl
    jl.graceful_error=e.exception
    message=str(jl.seval('sprint(showerror, graceful_error)'))
   except Exception:message='Julia exception could not be formatted; see log and Python traceback'
  (ROOT/'results'/'pysr_research_status.json').write_text(json.dumps(dict(status='SETUP_OR_RUN_ERROR',error=message,traceback=traceback.format_exc()),indent=2));raise
