"""Independent edge-by-edge checker for any simple regular Ala core."""
def verify(adj,w):
    n=len(adj);t=len(adj[0]);m=w['m'];k=w['k'];columns=[0]*n;V=[0,0,0];E=[0,0,0]
    assert 1<=t<=n and m>=1 and k>=1
    assert [len(w[x])for x in ['A','B','C','D']]==[m,n,n,k]
    for key in ['A','B','C','D']:
        for c in w[key]:assert c in [0,1,2];V[c]+=1
    for i,row in enumerate(adj):
        assert len(row)==t and len(set(row))==t
        for j in row:assert 0<=j<n;columns[j]+=1;E[(w['B'][i]+w['C'][j])%3]+=1
    assert columns==[t]*n
    for x in w['A']:
        for y in w['B']:E[(x+y)%3]+=1
    for x in w['C']:
        for y in w['D']:E[(x+y)%3]+=1
    assert max(V)-min(V)<=1 and max(E)-min(E)<=1
    assert sum(V)==m+2*n+k and sum(E)==n*(m+k+t)
    return {'status':'PASS','V':V,'E':E}
