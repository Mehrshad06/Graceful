"""Isolate PythonCall conversion without loading the regression engine."""
import pysr_research
import os,sys
if '--cached' in sys.argv:
 os.environ['PYTHON_JULIACALL_COMPILED_MODULES']='yes'
 os.environ['PYTHON_JULIACALL_OPTIMIZE']='2'
import json,traceback
from pathlib import Path
from juliacall import Main as jl,convert
ROOT=Path(__file__).resolve().parent
out={}
try:
 out['julia_smoke']=int(jl.seval('1+1'))
 convert(jl.Array,[]);out['conversion']='OK'
except Exception as e:
 out['conversion']='FAILED'
 try:
  jl.graceful_error=e.exception
  out['error']=str(jl.seval('sprint(showerror, graceful_error)'))
 except Exception:out['error']='native error formatter also failed'
(ROOT/'results'/('pysr_conversion_cached.json' if '--cached' in sys.argv else 'pysr_conversion_diagnostic.json')).write_text(json.dumps(out,indent=2));print(json.dumps(out,indent=2),flush=True)
