"""Verify all nine positive base graphs directly, without construction code."""
import json,argparse
from pathlib import Path
from exact_ala import verify,validate
def check(cert):
    if cert['status']!='ALL_OUTER_CERTIFIED':raise ValueError('not a complete certificate')
    adj=cert['input']['adjacency'];n,t=validate(adj,1,1);pairs=[]
    for seed in cert['seeds']:
        w=seed['witness'];m,k=seed['m'],seed['k']
        if w['m']!=m or w['k']!=k or w['n']!=n or w['t']!=t:raise ValueError('parameter mismatch')
        pairs.append((m,k));verify(adj,w)
    if sorted(pairs)!=[(m,k)for m in range(1,4)for k in range(1,4)]:raise ValueError('missing or repeated base')
    return {'status':'PASS','bases':9,'scope':'the given core, all positive outer sizes by the proved triple extension'}
if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('certificate');a=p.parse_args();data=json.loads(Path(a.certificate).read_text(encoding='utf-8-sig'))
    if isinstance(data,list):
        for cert in data:check(cert)
        print(json.dumps({'status':'PASS','certificates':len(data),'bases':9*len(data)}))
    else:print(json.dumps(check(data)))
