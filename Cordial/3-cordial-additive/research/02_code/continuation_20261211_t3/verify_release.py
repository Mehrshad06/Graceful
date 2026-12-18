from pathlib import Path
import argparse,gzip,hashlib,json,shutil,subprocess,tempfile
p=argparse.ArgumentParser();p.add_argument('--regenerate',action='store_true');a=p.parse_args()
CODE=Path(__file__).resolve().parent;ROOT=CODE.parent
if (ROOT/'validation/manifest.json').exists():
    def release_file(relative):return ROOT/relative
else:
    RESEARCH=CODE.parents[1];PHASE=CODE.name
    folders={'graphs':'04_graphs','certificates':'03_certificates','validation':'05_validation','proofs':'01_proofs'}
    def release_file(relative):
        parts=Path(relative).parts
        if parts[0]=='tools':return CODE.joinpath(*parts)
        return (RESEARCH/folders[parts[0]]/PHASE).joinpath(*parts[1:])
manifest=json.loads(release_file('validation/manifest.json').read_text())
def sha(p):
    h=hashlib.sha256()
    with p.open('rb') as f:
        for b in iter(lambda:f.read(1024*1024),b''):h.update(b)
    return h.hexdigest()
def run(*args):subprocess.run([str(x) for x in args],check=True)
with tempfile.TemporaryDirectory(prefix='ala_t3_verify_') as tmp:
    tmp=Path(tmp)
    for name,meta in manifest['data'].items():
        source=release_file(meta['path']);target=tmp/name
        if sha(source)!=meta['gzip_sha256']:raise RuntimeError('archive hash mismatch '+name)
        with gzip.open(source,'rb') as f,target.open('wb') as out:shutil.copyfileobj(f,out)
        if sha(target)!=meta['sha256']:raise RuntimeError('data hash mismatch '+name)
    for n,t in [(12,3),(12,9),(13,3),(13,10)]:
        check=tmp/f'check_{n}_{t}.json'
        run(CODE/'verify_witnesses.exe',tmp/f'n{n}_t{t}_witnesses.tsv',check,tmp/f'g_n{n}_t3.g6',int(t!=3))
        if json.loads(check.read_text())['core_witnesses']!=manifest['counts'][f'n{n}_t3']:raise RuntimeError('count mismatch')
    run(CODE/'verify_witnesses.exe',tmp/'symmetry_witnesses.tsv',tmp/'symmetry_check.json',tmp/'symmetry_matrices.txt',2)
    run(CODE/'verify_witnesses.exe',release_file('certificates/asymmetric_positive_witness.tsv'),tmp/'asymmetric_check.json',release_file('graphs/asymmetric_example.g6'),0)
    if a.regenerate:
        for n in [12,13]:
            graphs=tmp/f'new_n{n}.g6';normal=tmp/f'new_n{n}_t3.tsv';dual=tmp/f'new_n{n}_dual.tsv'
            run(release_file('tools/genbg.exe'),'-d3','-D3',n,n,graphs)
            run(CODE/'certify_g6.exe',graphs,n,normal,10000000,tmp/'new_search.json',dual)
            for witness,mode in [(normal,0),(dual,1)]:
                run(CODE/'verify_witnesses.exe',witness,tmp/'new_check.json',graphs,mode)
                if json.loads((tmp/'new_check.json').read_text())['core_witnesses']!=manifest['counts'][f'n{n}_t3']:raise RuntimeError('regeneration count mismatch')
print('PASS all compressed hashes, source pairing and independently walked witnesses')
