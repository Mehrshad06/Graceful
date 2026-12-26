"""Convert the JSON certificate to the verifier's simple integer format."""
import json
from pathlib import Path
root=Path(__file__).resolve().parent
family=json.loads((root/'certificate_limit3.json').read_text())
with (root/'certificate.txt').open('w',encoding='ascii') as output:
    print(len(family),file=output)
    for row in family:
        print(len(row),*(value for state in row for value in state),file=output)
