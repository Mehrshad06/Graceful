"""Reproduce and independently verify the explicit single-cycle case.
Run: python verify_case.py [w]
Without an argument, check the documented 252 test values.
"""
import sys,json

def construct(w):
    if type(w) is not int or w < 1:
        raise ValueError('w must be an integer >= 1')
    n=4*w+2
    return [[4*n],list(range(n)),
            [12*w+6-i if i<=w else 8*w+4-i if i<=3*w+1 else 16*w+8-i for i in range(n)],
            [5*w+2]]

def verify(w,layers):
    n=4*w+2;q=4*n
    a,b,c,d=layers
    labels=a+b+c+d
    if len(labels)!=2*n+2 or len(set(labels))!=len(labels):return False
    if any(type(x) is not int or not 0<=x<=q for x in labels):return False
    differences=[abs(a[0]-x) for x in b]
    differences += [abs(x-d[0]) for x in c]
    differences += [abs(b[i]-c[j]) for i in range(n) for j in [i,(i+1)%n]]
    return sorted(differences)==list(range(1,q+1))

if __name__=='__main__':
    values=[int(sys.argv[1])] if len(sys.argv)>1 else list(range(1,251))+[500,1000]
    for w in values:
        assert verify(w,construct(w)),w
    # A repeated vertex label must be rejected.
    bad=construct(1);bad[1][0]=bad[1][1];assert not verify(1,bad)
    print(json.dumps({'checks':len(values),'failures':0,'corrupt_example_rejected':True}))
    if len(values)==1:print(json.dumps({'w':values[0],'n':4*values[0]+2,'layers':construct(values[0])}))
