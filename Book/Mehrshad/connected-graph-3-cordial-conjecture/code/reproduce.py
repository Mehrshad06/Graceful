import argparse, gzip, hashlib, json, subprocess, tempfile
from pathlib import Path
p=argparse.ArgumentParser()
p.add_argument('--verify-exe', required=True)
p.add_argument('--geng')
p.add_argument('--solver')
a=p.parse_args()
root=Path(__file__).resolve().parents[1]
verify=str(Path(a.verify_exe).resolve())
geng=str(Path(a.geng).resolve()) if a.geng else None
solver=str(Path(a.solver).resolve()) if a.solver else None
if bool(geng)!=bool(solver): p.error('--geng and --solver must be supplied together')
manifest=json.loads((root/'validation/manifest.json').read_text(encoding='utf-8'))
def sha(p):
    h=hashlib.sha256()
    with p.open('rb') as f:
        for b in iter(lambda:f.read(1024*1024),b''):h.update(b)
    return h.hexdigest()
with tempfile.TemporaryDirectory(prefix='cordial_verify_') as tmp:
    tmp=Path(tmp)
    for n in range(1,11):
        pair=[]
        for name in [f'connected_n{n}.g6',f'connected_n{n}.labels16le.bin']:
            archive=root/'data'/(name+'.gz'); target=tmp/name
            entry=manifest['data'][name]
            if sha(archive)!=entry['gzip_sha256']: raise RuntimeError('archive hash mismatch '+name)
            with gzip.open(archive,'rb') as f,target.open('wb') as out:
                import shutil
                shutil.copyfileobj(f,out)
            if sha(target)!=entry['sha256']: raise RuntimeError('data hash mismatch '+name)
            pair.append(target)
        subprocess.run([verify,*map(str,pair),str(tmp/'validation.json')],check=True)
        result=json.loads((tmp/'validation.json').read_text())
        if result['graphs']!=manifest['counts'][str(n)]:raise RuntimeError('count mismatch')
        if geng:
            graphs=tmp/'regenerated.g6'; labels=tmp/'new.bin'
            subprocess.run([geng,'-c',str(n),str(graphs)],check=True)
            subprocess.run([solver,str(graphs),str(labels),str(tmp/'search.json')],check=True)
            subprocess.run([verify,str(graphs),str(labels),str(tmp/'new_validation.json')],check=True)
            if json.loads((tmp/'new_validation.json').read_text())['graphs']!=manifest['counts'][str(n)]:raise RuntimeError('regeneration count mismatch')
print('PASS all paired hashes and independent witnesses')
