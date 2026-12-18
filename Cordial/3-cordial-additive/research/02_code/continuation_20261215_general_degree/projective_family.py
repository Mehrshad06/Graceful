"""PG(2,3^a) core and a degree-independent order-three labeling certificate.

Pure Python finite fields: monic irreducible polynomial found by exhaustive
trial division. All positive a are supported mathematically; output size grows.
"""
from itertools import product
from functools import lru_cache
import argparse,json
from pathlib import Path
from orbit_lift import construct

def remainder(f,g):
    f=f[:]
    while f and f[-1]==0:f.pop()
    while len(f)>=len(g):
        c=f[-1]*pow(g[-1],-1,3)%3;shift=len(f)-len(g)
        for j,x in enumerate(g):f[j+shift]=(f[j+shift]-c*x)%3
        while f and f[-1]==0:f.pop()
    return f

def irreducible(a):
    if not isinstance(a,int)or a<1:raise ValueError('positive extension degree')
    for coeff in product(range(3),repeat=a):
        f=list(coeff)+[1]
        if a>1 and f[0]==0:continue
        good=True
        for d in range(1,a//2+1):
            for lower in product(range(3),repeat=d):
                if not remainder(f,list(lower)+[1]):good=False;break
            if not good:break
        if good:return f
    raise AssertionError('finite field existence theorem contradicted')

class Field:
    def __init__(self,a):self.a=a;self.q=3**a;self.polynomial=irreducible(a)
    @lru_cache(None)
    def digits(self,x):
        values=[]
        for _ in range(self.a):values.append(x%3);x//=3
        return tuple(values)
    def encode(self,d):return sum(x*3**i for i,x in enumerate(d))
    def add(self,x,y):return self.encode([(a+b)%3 for a,b in zip(self.digits(x),self.digits(y))])
    def neg(self,x):return self.add(x,x)
    def mul(self,x,y):
        d=[0]*(2*self.a-1)
        for i,a in enumerate(self.digits(x)):
            for j,b in enumerate(self.digits(y)):d[i+j]=(d[i+j]+a*b)%3
        for i in range(len(d)-1,self.a-1,-1):
            for j in range(self.a):d[i-self.a+j]=(d[i-self.a+j]-d[i]*self.polynomial[j])%3
        return self.encode(d[:self.a])
    def power(self,x,e):
        out=1
        while e:
            if e%2:out=self.mul(out,x)
            x=self.mul(x,x);e//=2
        return out
    @lru_cache(None)
    def inv(self,x):
        if x==0:raise ZeroDivisionError()
        return self.power(x,self.q-2)
    def normalize(self,v):
        factor=self.inv(next(x for x in v if x))
        return tuple(self.mul(x,factor)for x in v)

def plane(a):
    F=Field(a);q=F.q
    points=[(1,x,y)for x in range(q)for y in range(q)]+[(0,1,y)for y in range(q)]+[(0,0,1)]
    index={v:i for i,v in enumerate(points)};adj=[]
    for v in points:
        pivot=next(i for i,x in enumerate(v)if x);i,j=[k for k in range(3)if k!=pivot];neighbors=[]
        for u,w in [(1,z)for z in range(q)]+[(0,1)]:
            line=[0]*3;line[i]=u;line[j]=w
            line[pivot]=F.mul(F.neg(F.add(F.mul(v[i],u),F.mul(v[j],w))),F.inv(v[pivot]))
            neighbors.append(index[F.normalize(line)])
        adj.append(sorted(neighbors))
    pB=[index[F.normalize((F.add(x,y),F.add(y,z),z))]for x,y,z in points]
    pC=[index[F.normalize((x,F.add(F.neg(x),y),F.add(F.add(x,F.neg(y)),z)))]for x,y,z in points]
    # -x=2x and -y=2y in characteristic three: pC=(T^-1)^transpose.
    assert sum(pB[i]==i for i in range(len(points)))==1
    assert sum(pC[i]==i for i in range(len(points)))==1
    return {'a':a,'q':q,'n':len(points),'t':q+1,'field_polynomial':F.polynomial,'adjacency':adj,'permutation_B':pB,'permutation_C':pC}

def test():
    cases=[]
    for a in [1,2,3]:
        inp=plane(a);walks=0
        for m,k in [(1,1),(1,2),(1,3),(2,1),(2,2),(2,3),(3,1),(3,2),(3,3),(4,7)]:
            result=construct(inp['adjacency'],inp['permutation_B'],inp['permutation_C'],m,k);assert result['status']=='YES';walks+=1
        cases.append({'a':a,'q':inp['q'],'n':inp['n'],'t':inp['t'],'walks':walks,'polynomial':inp['field_polynomial']})
        if a==1:
            here=Path(__file__).parent;(here/'projective13_orbit_input.json').write_text(json.dumps(inp,indent=2));(here/'projective13_orbit_witness.json').write_text(json.dumps(result,indent=2))
    (Path(__file__).parent/'projective_validation.json').write_text(json.dumps({'status':'PASS','cases':cases},indent=2));print(json.dumps(cases))
if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('--a',type=int,default=1);p.add_argument('--output');p.add_argument('--test',action='store_true');a=p.parse_args()
    if a.test:test()
    elif a.output:Path(a.output).write_text(json.dumps(plane(a.a),indent=2))
    else:p.error('--output or --test required')
