"""Two-sided extension with only the actual edge orientations required."""
def extend(L,g,h,a,b):
    A,B,C,D=L;n=len(B);X=min(C);q=n*(len(A)+len(D)+2)
    if sorted(B)!=list(range(0,g*n,g)) or sorted(C)!=list(range(X,X+h*n,h)):raise ValueError('AP sets required')
    if min(A)<=max(B) or X<=max(B+D):raise ValueError('edge orientations required')
    if any(x<X and (X-x-1)%(h*n)<h for x in A):raise ValueError('future A-D vertex collision')
    return [[x+b*h*n for x in A]+[q+b*h*n+t*g*n-e for t in range(1,a+1) for e in range(g)],B,[x+b*h*n for x in C],D+[X+t*h*n-1-e for t in range(1,b+1) for e in range(h)]]
