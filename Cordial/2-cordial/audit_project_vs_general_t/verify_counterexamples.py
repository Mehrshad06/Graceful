from pathlib import Path
from itertools import product,combinations
import json
P=Path(__file__).resolve().parent
def count(R,A,B,C,D):
 n=len(R);e0=e1=0
 for a in A:
  for b in B:e1+=a!=b;e0+=a==b
 for i,row in enumerate(R):
  for j in row:e1+=B[i]!=C[j];e0+=B[i]==C[j]
 for c in C:
  for d in D:e1+=c!=d;e0+=c==d
 vs=A+B+C+D
 return dict(V0=vs.count(0),V1=vs.count(1),E0=e0,E1=e1)
def block_sum(graphs):
 out=[];offset=0
 for R in graphs:
  out += [{offset+j for j in row} for row in R];offset+=len(R)
 return out
def design(n,ds):return [{(i+d)%n for d in ds} for i in range(n)]
F=design(7,[0,1,3])
assert all(len(a&b)==1 for a,b in combinations(F,2))
# Row-profile certificates use exact incidence moments, with every possible subset size.
certificate3=[4*p*p-28*p+63 for p in range(8)]
assert min(certificate3)>7
G10=block_sum([F,[set(range(3)) for _ in range(3)]])
G12=block_sum([F,design(5,[0,1,2])])
assert all(len(row)==3 for row in G10+G12)
D5=design(11,[1,3,4,5,9])
assert all(len(a&b)==2 for a,b in combinations(D5,2))
certificate5=[8*p*p-88*p+275 for p in range(12)]
assert min(certificate5)>11
# PG(2,5), canonical projective point and line representatives.
vec=[]
for v in product(range(5),repeat=3):
 if not any(v):continue
 leading=next(x for x in v if x)
 if leading==1:vec.append(v)
assert len(vec)==31
PG=[{j for j,v in enumerate(vec) if sum(a*b for a,b in zip(u,v))%5==0} for u in vec]
assert all(len(x)==6 for x in PG)
assert all(sum(j in x for x in PG)==6 for j in range(31))
assert all(len(a&b)==1 for a,b in combinations(PG,2))
certificate6=[p*p-31*p+279 for p in range(32)]
assert min(certificate6)>31
G16=block_sum([D5,[set(range(5)) for _ in range(5)]])
w16=count(G16,[1,1],[1]*16,[0]*16,[0,0,0])
assert w16['E0']==w16['E1']==80 and abs(w16['V1']-w16['V0'])==1
G62=block_sum([PG,PG])
w62=count(G62,[0,1],[1]*62,[1]*3+[0]*59,[0]*6)
assert w62['E0']==w62['E1']==434 and w62['V0']==w62['V1']==66
C6=[{i,(i-1)%3} for i in range(3)]
G9=block_sum([C6,C6,C6])
profiles=[]
for c in product([0,1],repeat=9):
 if sum(c) not in [4,5]:continue
 rr=[sum(c[j] for j in row) for row in G9]
 profiles.append(dict(ones=sum(c),defects=sum(x!=1 for x in rr),all_pure=all(x in [0,2] for x in rr)))
assert min(x['defects'] for x in profiles)==3 and not any(x['all_pure'] for x in profiles)
# Matching profile in PDF p.10, n=3.
matching=[{i} for i in range(3)]
wm=count(matching,[0,1],[1,1,0],[1,0,1],[0,1])
assert wm['V1']-wm['V0']==2
# PDF p.43 falsely restricts outer imbalance to two.
G5=[set(range(5))-{i} for i in range(5)]
A=[1];B=[1,0,0,0,0];C=[0,1,1,1,1];D=[0]
K_e1=sum(a!=b for a in A for b in B)+sum(c!=d for c in C for d in D)
assert 2*K_e1-10==6
w5=count(G5,A,B,C,D)
Bflip=[1,1,0,0,0];Cold=[0]*5;Cnew=[0,0,1,0,0]
def middle(R,B,C):return 2*sum(B[i]!=C[j] for i,row in enumerate(R) for j in row)-sum(map(len,R))
assert middle(G5,Bflip,Cold)==middle(G5,Bflip,Cnew)
# A fixed T in an actual 4-regular graph defeats the naive weight/expectation/continuity argument.
r=[1]*5+[3,4,4]
R=[set() for _ in range(8)]
for offset,seq in [(0,r),(4,[4-x for x in r])]:
 pos=0
 for i,d in enumerate(seq):
  for k in range(d):R[i].add(offset+(pos+k)%4)
  pos+=d
assert all(len(row)==4 for row in R)
assert all(sum(j in row for row in R)==4 for j in range(8))
T=set(range(4));weights=[2*len(row&T)-4 for row in R]
assert weights==[-2]*5+[2,4,4]
states=[]
for S in combinations(range(8),4):
 z=sum(weights[i] for i in S);states.append((set(S),-2*z))
values=sorted({g for S,g in states})
assert 0 not in values and sum(g for S,g in states)==0
cross=next((sorted(S),g,sorted(U),h) for S,g in states for U,h in states if len(S^U)==2 and g<0<h)
# Arbitrary balanced cuts in K44 union K44 can have excluded row profiles 0,4.
K8=block_sum([[set(range(4)) for i in range(4)]]*2)
badB=[1,1,0,0,1,1,0,0];badC=[1]*4+[0]*4
opposite=[sum(badB[i]!=badC[j] for j in row) for i,row in enumerate(K8)]
assert set(opposite)=={0,4}
# The valid illustrative labeling at PDF p.71.
G3=[{0,1},{1,2},{2,0}]
example71=count(G3,[1,1,1],[1,0,0],[1,0,0],[1,0,0])
assert example71==dict(V0=6,V1=6,E0=12,E1=12)
assert sum([2]*7)==14 != 5*3
out=dict(degree5_n7_column_capacity=dict(n=7,t=5,target_C1=3,requested_row_counts=[2]*7,requested_column_sum=14,required_column_sum=15),status='PASS',matching_n3=dict(rows=[list(x) for x in matching],counts=wm),
 cycle_n9=dict(rows=[sorted(x) for x in G9],minimum_defects=3),
 fano=dict(rows=[sorted(x) for x in F],minimum_moment=min(certificate3),even_n10_rows=[sorted(x) for x in G10],even_n12_rows=[sorted(x) for x in G12]),
 degree5=dict(rows=[sorted(x) for x in G16],minimum_moment=min(certificate5),cordial_witness=w16),
 degree6=dict(rows=[sorted(x) for x in G62],minimum_moment=min(certificate6),cordial_witness=w62),
 outer_delta_n5=dict(rows=[sorted(x) for x in G5],delta_K=6,counts=w5),
 degree4_profiles=dict(rows=[sorted(x) for x in K8],B=badB,C=badC,opposite=opposite),
 weight_obstruction=dict(rows=[sorted(x) for x in R],T=sorted(T),weights=weights,attainable_g=values,crossing=cross),
 arithmetic=dict(abs_minus1_plus2=abs(-1+2),balanced_odd_outer_vertex_difference=0),
 capacity_n5_t5=dict(requested=3,available=2),example71=example71)
(P/'counterexamples.json').write_text(json.dumps(out,indent=2))
print({k:v.get('minimum_moment',v.get('minimum_defects','PASS')) if isinstance(v,dict) else v for k,v in out.items()})
