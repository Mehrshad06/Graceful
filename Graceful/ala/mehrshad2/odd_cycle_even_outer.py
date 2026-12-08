"""New proved connected n=5,n=11 families when one outer size is even.
The both-odd, both-greater-than-one case remains unproved here.
"""
from periodic_prefix import construct as periodic_construct
from connected_one_outer import construct as one_outer
from audit_t2 import reverse

class UnprovedCase(ValueError):pass

def seeds():
    c5=dict(parts=[5],m0=2,B_step=2,B_order=[0,2,4,1,3],D_start=11,D_fixed=[1],C_affine=[[5,3],[5,10],[0,5],[5,9],[5,6]])
    c11=dict(parts=[11],m0=2,B_step=2,B_order=list(range(11)),D_start=25,D_fixed=[5],C_affine=[[11,13],[11,22],[11,23],[11,16],[11,7],[0,11],[11,19],[0,3],[11,20],[11,21],[0,13]])
    return {5:c5,11:c11}

def construct(m,n,k):
    if n not in [5,11] or m<1 or k<1:raise ValueError('n=5 or11 and positive m,k required')
    if k==1:return one_outer(m,n)
    if m==1:return reverse(one_outer(k,n))
    if m%2==0:return periodic_construct(seeds()[n],m,k)
    if k%2==0:return reverse(periodic_construct(seeds()[n],k,m))
    raise UnprovedCase('Both outer sizes are odd and greater than one; this formula family does not classify that case.')
