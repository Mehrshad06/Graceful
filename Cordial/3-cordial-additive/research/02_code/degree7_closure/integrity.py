"""Read-only protection of the previously confirmed research and book trees."""
from pathlib import Path
import hashlib,json,sys
HERE=Path(__file__).resolve().parent
R=Path('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research')
B=Path('C:/0Me/IUST/Graceful/Book/Mehrshad/3-cordial-additive')
def digest(p):
    h=hashlib.sha256()
    with p.open('rb')as f:
        for b in iter(lambda:f.read(1024*1024),b''):h.update(b)
    return h.hexdigest()
def check():
    cert=HERE if (HERE/'protected_all.json').exists() else HERE.parents[1]/'03_certificates/degree7_closure'
    manifests=[cert/'baseline_hashes.json',cert/'protected_all.json']
    count=0;bad=[];unique={}
    for manifest in manifests:
        assert manifest.exists(),str(manifest)
        d=json.loads(manifest.read_text(encoding='utf-8-sig'));count+=len(d)
        for name,expected in d.items():
            if name in unique:assert unique[name].lower()==expected.lower()
            unique[name]=expected
            p=Path(name)
            if not p.is_file()or digest(p).lower()!=expected.lower():bad.append(name)
    out=dict(status='PASS' if not bad else 'FAIL',unchanged=not bad,manifest_entries=count,protected_unique_files=len(unique),
             changed=sorted(set(bad)),hash_comparison='case-insensitive hexadecimal')
    target=Path(sys.argv[1]) if len(sys.argv)>1 and sys.argv[1]!='snapshot' else HERE/'integrity_result.json'
    target.write_text(json.dumps(out,indent=2),encoding='utf8')
    print(json.dumps(out,indent=2))
    assert not bad
if __name__=='__main__':
    if sys.argv[1:] == ['snapshot']:
        old=HERE/'protected_all.json'
        if old.exists():raise RuntimeError('Do not replace the initial manifest')
        check()
        files=[p for root in (R,B)for p in root.rglob('*')if p.is_file()and 'degree7_closure' not in p.parts]
        old.write_text(json.dumps({str(p):digest(p)for p in files},indent=2),encoding='utf8')
        print('All prior files recorded',len(files))
    else:check()

