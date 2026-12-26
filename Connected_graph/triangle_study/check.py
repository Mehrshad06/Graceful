"""Compile and run the independent certificate checker."""
import json
import subprocess
import tempfile
from pathlib import Path

ROOT=Path(__file__).resolve().parent

def main():
    with tempfile.TemporaryDirectory(prefix='cordial_triangle_') as temporary:
        executable=Path(temporary)/'check_certificate.exe'
        subprocess.run(['g++','-O3','-std=c++17',str(ROOT/'check_certificate.cpp'),
                        '-o',str(executable)],check=True)
        result=subprocess.run([str(executable),str(ROOT/'certificate.txt')],
                              check=True,capture_output=True,text=True)
    print(result.stdout,end='')
    (ROOT/'certificate_validation.json').write_text(
        json.dumps(dict(status='PASS',output=result.stdout.strip()),indent=2),encoding='utf8')

if __name__=='__main__':
    main()
