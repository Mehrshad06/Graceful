from pathlib import Path
import runpy
root=Path(__file__).resolve().parents[2]
runpy.run_path(str(root/"tools"/"verify_repository.py"),run_name="__main__")
