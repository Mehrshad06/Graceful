from pathlib import Path
import json,subprocess,sys
if not __debug__:raise RuntimeError("Do not use -O")
home=Path(__file__).resolve().parents[1]
exe=Path(sys.argv[1]).resolve() if len(sys.argv)>1 else home/'Code/label.exe'
data=json.loads((home/'Code/constants.json').read_text())
def edges(r,s):
    for j in range(0,2*r,2):
        yield from [(j,j),(j+1,j),(j+1,j+1),(j,j+1)]
    for j in range(2*r,2*r+3*s,3):
        for x,y in [(0,1),(2,1),(2,0),(1,0),(1,2),(0,2)]:yield j+x,j+y
def H(z,u,c,a):
    if a==1:return u if (z-u)%4==0 else u+c
    return u if (z-u)%8 in (0,2) else u+c
def core(r,s,a,u,b,z):
    c=2*r+3*s;x=c//2+1+c%2
    assert sorted(b)==list(range(c))
    assert sorted(z)==[4*(i//2)+i%2 if c%2 else 2*i for i in range(c)]
    if a:
        assert u in z and u+c in z and 1<=x+u-a<=2*c-1
        if a==1:assert c%4
        else:assert c%8==4 and u%2==0
    dif=[]
    for i,j in edges(r,s):
        d=z[j]-b[i];dif.append(x+d)
        if a:assert (z[j]<H(z[j],u,c,a))==(d<u-a)
    assert sorted(dif)==list(range(1,2*c))+[2*c+c%2]
for row in data['seeds']:core(*row)
def block(a,h,q,b,z):
    assert len(z)==len(b)==2*h and sorted(b)==list(range(2*h))
    for e in [0,1]:
        assert sorted(y for x,y in zip(b,z) if x//h==e)==[4*i if a==1 else 8*(i//2)+2*(i%2) for i in range(h)]
    dif=[]
    for i,j in edges(0,2*h//3):
        assert b[i]//h==b[j]//h
        d=z[j]-b[i];dif.append(d)
        if q>=0:assert (z[j]<q+2*h*(b[i]//h))==(d<q-a)
    assert sorted(dif)==list(range(-h-a,3*h-a))
for i,row in enumerate(data['patterns']):block(1 if i==0 else 2,*row)
def insert(r,s,a,u,b,z,index):
    c=len(b);h,q,b1,z1=data['patterns'][index]
    B=[x+h for x in b]+[x+c*(x//h) for x in b1]
    Z=[y if y<H(y,u,c,a) else y+4*h for y in z]+[y+u+c*(x//h) for x,y in zip(b1,z1)]
    new=r,s+2*h//3,(a if q>=0 else 0),u+q,B,Z
    core(*new)
    return new
steps=0
for row in data['seeds']:
    a=row[2]
    if a:
        for t in range(40):
            if a==2:insert(*row,2);steps+=1
            row=insert(*row,a-1);steps+=1
print('PASS',len(data['seeds']),'seeds, 3 patterns,',steps,'insertions',flush=True)
def graph(r,s,m,k):
    n=2*r+3*s;q=n*(m+k+2)
    raw=subprocess.check_output([str(exe),str(r),str(s),str(m),str(k)],text=True)
    A,B,C,D=[list(map(int,line.split())) for line in raw.splitlines()]
    assert list(map(len,(A,B,C,D)))==[m,n,n,k]
    assert len(set(A+B+C+D))==m+k+2*n and min(A+B+C+D)==0 and max(A+B+C+D)==q
    cross=[abs(x-y) for X,Y in [(A,B),(C,D)] for x in X for y in Y]
    mid=[abs(B[i]-C[j]) for i,j in edges(r,s)]
    assert sorted(mid+cross)==list(range(1,q+1))
    return dict(r=r,s=s,m=m,n=n,k=k,q=q,A=A,B=B,C=C,D=D)
cases={(r,s,m,m+1) for r in [0,1,2,3,4,9,15,28] for s in [*range(2,41),63,64,65,66,101,201] if r or s>2 for m in ([3,4,5,6] if s%2 else [1,2,5,6])}
cases.update((r,s,17,6) for r in [1,2] for s in [0,1,499,500,501,502,1001,1002])
for t in sorted(cases):graph(*t)
print('PASS',len(cases),'whole graphs')
