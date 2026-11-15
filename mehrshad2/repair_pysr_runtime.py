"""Idempotently skip only local Julia's optional interactive REPL warmup."""
from pathlib import Path
import shutil
ROOT=Path(__file__).resolve().parent
def main():
 p=ROOT/'pysr_runtime'/'julia_project'/'pyjuliapkg'/'install'/'share'/'julia'/'stdlib'/'v1.11'/'REPL'/'src'/'precompile.jl'
 s=p.read_text()
 if 'GRACEFUL_SKIP_REPL_WORKLOAD' in s:print('Local REPL warmup guard already installed');return
 marker='\ngenerate_precompile_statements()\n'
 if s.count(marker)!=1:raise ValueError('Unexpected Julia source; inspect rather than patch blindly')
 backup=p.with_name('precompile.original.jl')
 if not backup.exists():shutil.copyfile(p,backup)
 p.write_text(s.replace(marker,'\nif get(ENV, "GRACEFUL_SKIP_REPL_WORKLOAD", "0") != "1"\n    generate_precompile_statements()\nend\n'))
 print('Guard installed in local Julia copy; scientific package source unchanged')
if __name__=='__main__':main()
