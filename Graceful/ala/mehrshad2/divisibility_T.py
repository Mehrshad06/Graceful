"""Independent port of existing family T; no claim for arbitrary regular cores."""
import json
from pathlib import Path
def construct(m,n,t,k):
 if min(m,k,t)<1 or n<=t or n%t or (n//t)%2!=1 or m%t:raise ValueError('T requires t<n, t|n, odd n/t, t|m')
 r=n//t;h=(r-1)//2;X=k*n+1+t*h+n*(t-1)
 B=[t*(r*b+(a//2 if a%2==0 else (a+r)//2)) for a in range(r) for b in range(t)]
 return [[(k+t+t*(p+1))*n-e for p in range(m//t) for e in range(t)],B,[X+j for j in range(n)],[X-1-n*l for l in range(k)]]
def verify(m,n,t,k,L):
 A,B,C,D=L;q=n*(m+t+k);flat=sum(L,[])
 assert list(map(len,L))==[m,n,n,k] and len(set(flat))==len(flat)
 assert all(type(x)==int and 0<=x<=q for x in flat)
 diff=[abs(a-b) for a in A for b in B]+[abs(B[i]-C[(i+s)%n]) for i in range(n) for s in range(t)]+[abs(c-d) for c in C for d in D]
 assert sorted(diff)==list(range(1,q+1))
def main():
 count=0
 for t in range(1,9):
  for r in [3,5,7,9,11]:
   for m in [t,2*t,5*t]:
    for k in [1,2,3,7,12]:
     n=t*r;L=construct(m,n,t,k);verify(m,n,t,k,L);count+=1
     A,B,C,D=L;rev=[D,[C[-i%n] for i in range(n)],[B[-i%n] for i in range(n)],A]
     verify(k,n,t,m,rev);count+=1
 examples=[dict(m=m,n=n,t=t,k=k,layers=construct(m,n,t,k)) for m,n,t,k in [(3,9,3,1),(4,12,4,2),(6,15,3,2)]]
 out=dict(checks=count,failures=0,examples=examples,negative=dict(m=3,n=6,t=3,k=1,q=42,reason='All degrees even, but sum(1..42)=903 odd'),source='Recovered existing family T from mehrshad/Graceful_Ala/constructions.h')
 (Path(__file__).parent/'results'/'divisibility_T_validation.json').write_text(json.dumps(out,indent=2))
 print(json.dumps(out))
if __name__=='__main__':main()
