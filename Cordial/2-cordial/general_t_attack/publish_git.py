"""Publish exact existing Git objects via GitHub API if HTTPS push times out.

Default mode validates the local commit sequence without network writes.
Credentials are obtained from Git's configured helper and never printed or saved.
"""
import argparse
import base64
import json
from pathlib import Path
import subprocess
import urllib.request
import urllib.error

REPO=Path(__file__).resolve().parents[3]
API='https://api.github.com/repos/Mehrshad06/Graceful'

def git(*args):
    return subprocess.check_output(['git',*args],cwd=REPO)

def request(path,credential,body=None,method=None):
    payload=None if body is None else json.dumps(body).encode()
    headers={'Accept':'application/vnd.github+json','Content-Type':'application/json',
             'User-Agent':'Graceful-research-publisher',
             'Authorization':'Basic '+base64.b64encode(credential.encode()).decode()}
    req=urllib.request.Request(API+path,data=payload,headers=headers,method=method)
    with urllib.request.urlopen(req,timeout=60) as response:
        return json.load(response)

def publish():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--publish',action='store_true')
    args=parser.parse_args()
    assert git('branch','--show-current').decode().strip()=='main'
    assert git('remote','get-url','origin').decode().strip()=='https://github.com/Mehrshad06/Graceful.git'
    remote=git('ls-remote','origin','refs/heads/main').decode().split()[0]
    head=git('rev-parse','HEAD').decode().strip()
    git('merge-base','--is-ancestor',remote,head)
    pending=git('rev-list','--reverse',remote+'..'+head).decode().split()
    print('Pending commits:',len(pending),flush=True)
    if not args.publish:
        print('Read-only validation passed; use --publish for the authorized update.')
        return
    filled=subprocess.run(['git','credential','fill'],input=b'protocol=https\nhost=github.com\n\n',
                          stdout=subprocess.PIPE,stderr=subprocess.PIPE,cwd=REPO,check=True)
    fields=dict(line.split('=',1) for line in filled.stdout.decode().splitlines() if '=' in line)
    credential=fields['username']+':'+fields['password']
    assert request('/git/ref/heads/main',credential)['object']['sha']==remote
    for commit in pending:
        parent=git('rev-parse',commit+'^').decode().strip()
        tree=git('rev-parse',commit+'^{tree}').decode().strip()
        parent_tree=git('rev-parse',parent+'^{tree}').decode().strip()
        changes=git('diff-tree','--no-commit-id','--name-only','-r','-z',parent,commit).split(b'\0')
        entries=[]
        for raw_path in changes:
            if not raw_path: continue
            path=raw_path.decode()
            listing=git('ls-tree',commit,'--',path).decode().strip()
            assert listing,'This publisher deliberately excludes deletions.'
            mode,kind,blob=listing.split('\t',1)[0].split()
            assert kind=='blob'
            content=git('cat-file','blob',blob)
            print('Upload',path,len(content),'bytes',flush=True)
            uploaded=request('/git/blobs',credential,{'content':base64.b64encode(content).decode(),'encoding':'base64'})
            assert uploaded['sha']==blob
            entries.append({'path':path,'mode':mode,'type':'blob','sha':blob})
        uploaded_tree=request('/git/trees',credential,{'base_tree':parent_tree,'tree':entries})
        assert uploaded_tree['sha']==tree
        raw_commit=git('cat-file','commit',commit).decode()
        message=raw_commit.split('\n\n',1)[1]
        author=git('show','-s','--format=%an%n%ae%n%aI',commit).decode().splitlines()
        committer=git('show','-s','--format=%cn%n%ce%n%cI',commit).decode().splitlines()
        body={'message':message,'tree':tree,'parents':[parent],
              'author':dict(zip(('name','email','date'),author)),
              'committer':dict(zip(('name','email','date'),committer))}
        uploaded_commit=request('/git/commits',credential,body)
        assert uploaded_commit['sha']==commit,'Do not update a ref unless the commit matches exactly.'
        print('Verified exact commit',commit,flush=True)
    assert request('/git/ref/heads/main',credential)['object']['sha']==remote
    result=request('/git/refs/heads/main',credential,{'sha':head,'force':False},method='PATCH')
    assert result['object']['sha']==head
    print('Published exact local HEAD to main:',head)

if __name__=='__main__':
    try:
        publish()
    except urllib.error.HTTPError as error:
        raise SystemExit('GitHub API returned HTTP '+str(error.code))
