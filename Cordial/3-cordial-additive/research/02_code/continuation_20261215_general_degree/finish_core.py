"""Simplest outer formula at n=0 mod3; general residue patch otherwise."""
from core_completion import complete as residue_complete

def complete(n,t,B,C,m,k):
    if n%3:return residue_complete(n,t,B,C,m,k)
    if min(m,k)<1:raise ValueError('positive outer sizes required')
    if [B.count(i)for i in range(3)]!=[n//3]*3 or [C.count(i)for i in range(3)]!=[n//3]*3:raise ValueError('uniform middle labels required')
    return {'m':m,'n':n,'k':k,'t':t,'A':[i%3 for i in range(m)],'B':B[:],'C':C[:],'D':[(m+i)%3 for i in range(k)]}
