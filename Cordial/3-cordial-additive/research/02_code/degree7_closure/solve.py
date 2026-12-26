from pathlib import Path
import sys,json
def solve(g,m,k):
    n=len(g);t=len(g[0])
    if n==17 and t in (7,10):
        from construct17 import solve as run
    elif n==16 and t==9:
        from construct16_comp import solve as run
    elif n>=27 and t in (7,n-7):
        from construct import solve as run
    else:
        raise ValueError("Outside this new bundle's certified domain. Sizes 18..26 remain open here.")
    return run(g,m,k)
if __name__=='__main__':
    source,m,k,out=sys.argv[1:]
    g=json.loads(Path(source).read_text(encoding='utf-8-sig'))['adjacency']
    Path(out).write_text(json.dumps(solve(g,int(m),int(k)),indent=2),encoding='utf8')
