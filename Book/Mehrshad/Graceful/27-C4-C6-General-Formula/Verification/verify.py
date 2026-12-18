from pathlib import Path
import subprocess,sys
exe=Path(sys.argv[1]) if len(sys.argv)>1 else Path(__file__).resolve().parent.parent/'Code'/'label.exe'
def verify(r,m,k):
    n=2*r+3
    a,b,c,d=[list(map(int,line.split())) for line in subprocess.check_output([str(exe),str(r),str(m),str(k)],text=True).splitlines()]
    q=n*(m+k+2)
    assert list(map(len,(a,b,c,d)))==[m,n,n,k]
    assert len(set(a+b+c+d))==m+k+2*n and min(a+b+c+d)==0 and max(a+b+c+d)==q
    # Walk around each cycle in order.
    cycles=[(b[i],c[i],b[i+1],c[i+1]) for i in range(0,2*r,2)]
    cycles.append((b[-3],c[-2],b[-1],c[-3],b[-2],c[-1]))
    core=[abs(x-y) for p in cycles for x,y in zip(p,p[1:]+p[:1])]
    outside=[abs(x-y) for X,Y in [(a,b),(c,d)] for x in X for y in Y]
    assert sorted(core+outside)==list(range(1,q+1))
    e=k if k%2==0 and k>=4 and m>=k-1 else m
    target=([0]+list(range(2,2*n+1))) if e%4==0 else (list(range(1,2*n))+[2*n+1])
    assert sorted(v-4*n*(e//4) for v in core)==target
    if (r,m,k)==(3,3,4):print('Example BC',sorted(core))
cases=[(r,m,m+1) for r in [1,2,3,4,5,9,10,11,17,32,75,100,301,502] for m in [3,4,5,6,7,8,9,10,31,40,51,66]]
cases.extend([(1000,6,19),(1001,21,4),(2,1001,1002),(3,1002,1001)])
for row in cases:verify(*row)
print('PASS',len(cases),'independent cycle checks')
