import json
from pathlib import Path
if not __debug__:raise RuntimeError('Enable assertions')
base=Path(__file__).resolve().parent
def edges(r,s):
    for i in range(0,2*r,2):
        for x in range(i,i+2):
            for y in range(i,i+2):yield x,y
    for j in range(2*r,2*r+3*s,3):
        for x,y in [(0,1),(2,1),(2,0),(1,0),(1,2),(0,2)]:yield j+x,j+y
def seed(r,s,key,B,Z):
    c=2*r+3*s
    assert sorted(B)==list(range(c))
    assert sorted(Z)==[4*(i//2)+i%2 if c%2 else 2*i for i in range(c)]
    dif=[]
    for i,j in edges(r,s):
        x,z=B[i],Z[j];d=z-x
        dif.append(d+c//2+1+c%2)
        if len(key)==1:
            u=key[0]
            assert 1<=c//2+c%2+u<=2*c-1
            assert u in Z and u+c in Z and c%4
            assert (z<(u if (z-u)%4==0 else u+c))==(d<u-1)
        elif len(key)==4:
            a,b,u,w=key
            cuts=[u-b,u-a,w-b,w-a]
            assert c%2==0 and 0<=a<=b<=c and 0<=u<=w<=2*c and not(u%2 or w%2)
            assert [-c//2]+cuts+[3*c//2]==sorted([-c//2]+cuts+[3*c//2])
            assert 2*((z>=u)+(z>=w))-(x>=a)-(x>=b)==sum(d>=v for v in cuts)-1
        else:assert not key
    assert sorted(dif)==list(range(1,2*c))+[2*c+c%2]
rows=json.loads((base/'seeds.json').read_text())
for row in rows:seed(*row)
def convert(f):
 a=json.loads(f.read_text());r,s=a['r'],a['s'];c=2*r+3*s
 B=a['B'];Z=[y-(c//2+1+c%2) for y in a['C']]
 for j in range(2*r,c,3):Z[j:j+3]=Z[j+2:j+3]+Z[j:j+2]
 row=[r,s,[a['U']] if a['U'] is not None else [],B,Z]
 seed(*row);return row
row=convert(base/'s28r1.json')
assert row==json.loads((base/'seed28.json').read_text())
print(row[:3],len(rows))
assert row[:3]==[1,28,[14]]
assert sorted(z-b for i,j in edges(1,28) for b,z in [(row[3][i],row[4][j])])==list(range(-43,129))
def construct(r):
 if r%2:
  u=(r-1)//2;U=14;c=86;B=[];Z=[]
  for i in range(u):
   j=4*i+U
   B.extend([2*i,2*i+1,c+2*u+2*i,c+2*u+2*i+1])
   Z.extend([j,j+4*u,j+c,j+c+4*u])
  B.extend(b+2*u for b in row[3])
  Z.extend(z+8*u*(z>=(14 if z%4==2 else 100)) for z in row[4])
 else:
  _,_,(a,b,v,w),B0,Z0=next(t for t in rows if t[1]==14)
  t=r//2
  B1=[j for i in range(t) for j in (a+i,b+t+i)]+[x+t*((x>=a)+(x>=b)) for x in B0]
  Z1=[j for i in range(t) for j in (v+2*i,w+2*t+2*i)]+[z+2*t*((z>=v)+(z>=w)) for z in Z0]
  B=[];Z=[]
  for lo,hi in [(0,2*t),(2*t,len(B1))]:
   for j in [0,1]:
    B.extend(2*x+j for x in B1[lo:hi]);Z.extend(2*y+2*j for y in Z1[lo:hi])
 return B,Z
def check(r,m):
 B,Z=construct(r);n=2*r+84;k=m+1
 if k%2:k,m=m,k
 q=n*(m+k+2)
 A=[n*(k+3+i) for i in range(m)]
 C=[k*n+n//2+1+z for z in Z]
 D=[k*n+n//2-i%2-2*n*(i//2) for i in range(k)]
 assert len(set(A+B+C+D))==m+k+2*n and min(A+B+C+D)==0 and max(A+B+C+D)==q
 E=[abs(B[i]-C[j]) for i,j in edges(r,28)]+[abs(x-y) for X,Y in [(A,B),(C,D)] for x in X for y in Y]
 assert sorted(E)==list(range(1,q+1))
rs=[*range(101),201,222,1000,1001]
for r in rs:
 seed(r,28,[],*construct(r))
 for m in [1,2,3,4,5,6,11,20]:check(r,m)
print('PASS',len(rs)*8,'whole graphs')
for s in range(28,501,2):
 for r in range(0,301):
  n=2*r+3*s
  if n%4 or (s%4 and r==1):continue
  for z in (2*(s//4),s-2*(s//4)):
   assert 2<=z<s and z%2==0 and (n//2-3*z)%2==0 and n//2>=3*z
print('PASS split arithmetic')
