import json,subprocess,sys
from pathlib import Path
root=Path(__file__).resolve().parents[1]
exe=Path(sys.argv[1]).resolve() if len(sys.argv)>1 else root/'Code/label.exe'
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
def check(r,s,m,k):
    data=subprocess.check_output([str(exe),*map(str,(r,s,m,k))],text=True)
    A,B,C,D=[list(map(int,x.split())) for x in data.splitlines()]
    n=2*r+3*s;q=n*(m+k+2)
    assert list(map(len,[A,B,C,D]))==[m,n,n,k]
    assert len(set(A+B+C+D))==m+2*n+k and min(A+B+C+D)==0 and max(A+B+C+D)==q
    core=[abs(B[i]-C[j]) for i,j in edges(r,s)]
    ext=[abs(x-y) for X,Y in [(A,B),(C,D)] for x in X for y in Y]
    assert sorted(core+ext)==list(range(1,q+1))
    if (r,s,m,k)==(2,3,3,4):print('Example BC',sorted(core))
if not __debug__:raise RuntimeError('Enable assertions')
rows=json.loads((root/'Code/seeds.json').read_text())
for row in rows:seed(*row)
cases={(r,s,m,m+1) for s in range(2,27) for r in [1,2,3,4,5,9,13,21,29,37,61,125,333] for m in ([1,2,3,6] if s%2==0 else [3,4,5,6])}
cases.update((6*h-3*s//2,s,1,2) for h in [4,7,12,27,100] for s in range(2,4*h+1,2))
cases.update((0,s,3,4) for s in range(3,27))
for h in range(8,79,2):
    for l in (5,17,101):
        s=2*(h//6)*l
        cases.add(((h*l-3*s)//2,s,2,1))
for row in sorted(cases):check(*row)
print('PASS',len(rows),'seeds and',len(cases),'full graphs')

