"""Independent exact-integer audit; no old files are modified."""
from pathlib import Path
from collections import Counter
import csv,json,re,random
ROOT=Path(__file__).resolve().parent
OLD=ROOT.parent/'mehrshad'/'Graceful_Ala'
def edges(m,n,k):
 for a in range(m):
  for b in range(n): yield a,m+b
 for b in range(n):
  for c in [b,(b+1)%n]: yield m+b,m+n+c
 for c in range(n):
  for d in range(k): yield m+n+c,m+2*n+d
def verify(m,n,k,L):
 if len(L)!=4 or list(map(len,L))!=[m,n,n,k]: return 'layer sizes'
 lab=sum(L,[]); q=n*(m+k+2)
 if any(type(x)!=int or not 0<=x<=q for x in lab): return 'label range/type'
 if len(set(lab))!=len(lab): return 'duplicate vertex'
 dif=[abs(lab[u]-lab[v]) for u,v in edges(m,n,k)]
 return None if sorted(dif)==list(range(1,q+1)) else 'edge differences'
def R(m,n,k):
 h=(n-2)//4; r=n//2; x=n+h+1+r*(k-1); y=(k+2)*n-h
 C=[None]*n
 for j in range(h+1,h+r+1): C[j]=x+h+r-j
 for j in range(h+1): C[j]=y+h-j
 for j in range(n-h,n): C[j]=y+h+n-j
 return [[(k+3+j)*n for j in range(m)],list(range(n)),C,[n+h+r*l for l in range(k)]]
def S(m,n,k):
 h=n//4; B=[]; X=k*n+1+2*h
 for i in range(n):
  b=2*h-1 if i==n-1 else 2*(h-2-i)+1 if i<=h-2 else 2*(3*h-2-i) if i<=3*h-2 else 2*(5*h-2-i)+1
  B.append(b)
 return [[(k+3+j)*n for j in range(m)],B,[X+2*j for j in range(n)],[X-1-e-2*n*l for l in range(k//2) for e in range(2)]]
def reverse(L):
 A,B,C,D=L; n=len(B)
 return [D,[C[-i%n] for i in range(n)],[B[-i%n] for i in range(n)],A]
def parse(p):
 text=p.read_text(encoding='utf-8',errors='replace'); rows={}
 for name,nums in re.findall(r'^\s*([ABCD]):\s*([^\r\n]*)',text,re.M): rows[name]=list(map(int,nums.split()))
 return [rows[x] for x in 'ABCD'] if len(rows)==4 else None

def main():
 out=ROOT/'results'; out.mkdir(exist_ok=True)
 counts=Counter(); failures=[]; rng=random.Random(20261112)
 for n in range(3,101):
  for m in range(1,13):
   for k in range(1,25):
    if n%4==2: L=R(m,n,k); tag='R'
    elif n%4==0 and (m%2==0 or k%2==0): L=S(m,n,k) if k%2==0 else reverse(S(k,n,m)); tag='S'
    else: continue
    err=verify(m,n,k,L); counts[tag]+=1
    if err: failures.append([m,n,k,tag,err])
 for _ in range(200):
  n=4*rng.randrange(1,151)+rng.choice([0,2]); m=rng.randrange(1,30); k=rng.randrange(1,30)
  if n%4==0: k=2*k
  L=R(m,n,k) if n%4==2 else S(m,n,k)
  err=verify(m,n,k,L); counts['random_large']+=1
  if err: failures.append([m,n,k,'large',err])
 certificates=[]; dataset=[]
 for p in sorted((OLD/'tgen'/'sa_ext').glob('*_2_*.txt')):
  n,t,k=map(int,p.stem.split('_')); L=parse(p)
  if L is None:
   certificates.append({'path':str(p),'n':n,'k':k,'status':'UNKNOWN','reason':'no witness in heuristic output'}); continue
  err=verify(1,n,k,L)
  if err: failures.append([str(p),err]); continue
  if sorted(L[1])!=list(range(n)) or L[0]!=[n*(k+3)]: failures.append([str(p),'extension premise']); continue
  certificates.append({'path':str(p),'n':n,'k':k,'status':'VERIFIED_EXT','labels':L})
  for m in [1,2,7,31]:
   LL=[[n*(k+3+j) for j in range(m)],L[1],L[2],L[3]]
   err=verify(m,n,k,LL); counts['extended_certificates']+=1
   if err: failures.append([str(p),m,err])
  # Preserve raw witnesses, never mix inconsistent solutions as one target function.
  for layer,labels in zip('ABCD',L):
   for i,y in enumerate(labels): dataset.append([p.stem,n,k,layer,i,y])
 classified=[]
 for p in sorted((OLD/'tgen'/'cls').glob('*_2_*.txt')):
  parts=p.stem.split('_')
  if len(parts)!=4: continue
  m,n,t,k=map(int,parts); L=parse(p)
  if L is not None:
   err=verify(m,n,k,L); counts['old_classified_witnesses']+=1
   if err: failures.append([str(p),err])
   classified.append({'m':m,'n':n,'k':k,'status':'INVALID' if err else 'VERIFIED_GRACEFUL','source':str(p)})
 report={'bounds':{'R_S':{'n':[3,100],'m':[1,12],'k':[1,24]},'random_seed':20261112},'counts':dict(counts),'failures':failures,'certificates':certificates,'classified':classified,'note':'Finite validation is not a proof for unbounded parameters. UNKNOWN is never non-graceful.'}
 (out/'t2_audit.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
 with (out/'raw_t2_witnesses.csv').open('w',newline='',encoding='utf-8') as f:
  w=csv.writer(f); w.writerow(['witness','n','k','layer','index','label']); w.writerows(dataset)
 print(json.dumps({'counts':dict(counts),'failures':failures,'extension_found':sum(x['status']=='VERIFIED_EXT' for x in certificates),'extension_unknown':sum(x['status']=='UNKNOWN' for x in certificates),'classified':len(classified)},indent=2))
 if failures: raise SystemExit(1)
if __name__=='__main__': main()
