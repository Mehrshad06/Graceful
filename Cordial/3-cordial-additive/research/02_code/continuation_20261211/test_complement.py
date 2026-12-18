from pathlib import Path
import json,itertools
HERE=Path(__file__).resolve().parent
def conv(a,b):return tuple(sum(a[i]*b[(s-i)%3] for i in range(3)) for s in range(3))
def rotate(a,k):return tuple(a[(i-k)%3] for i in range(3))
checks=0
for n in range(2,121):
 q,s=divmod(n,3);base=(q,q,q) if s==0 else (q+1,q,q) if s==1 else (q,q+1,q+1)
 for t in range(1,n):
  K,r=divmod(n*t,3);Kc,rc=divmod(n*(n-t),3)
  core=(K+r,K,K)
  complete=conv(base,base);dual=tuple(complete[i]-core[i] for i in range(3))
  target=(Kc+rc,Kc,Kc) if r!=2 else (Kc,Kc+1,Kc+1)
  assert dual==target,(n,t,dual,target)
  if r==2:
   balanced=(K,K+1,K+1);assert tuple(complete[i]-balanced[i] for i in range(3))==(Kc+2,Kc,Kc)
  for b,c in itertools.product(range(3),repeat=2):
   P=conv(rotate(base,b),rotate(base,c));a=rotate(core,b+c);d=tuple(P[i]-a[i] for i in range(3));assert d==rotate(target,b+c);checks+=1
def walk(A,B,C,D,M):
 V=tuple((A+B+C+D).count(str(i)) for i in range(3));E=[0,0,0]
 for a in A:
  for b in B:E[(int(a)+int(b))%3]+=1
 for i,row in enumerate(M):
  for j,x in enumerate(row):
   if x=='1':E[(int(B[i])+int(C[j]))%3]+=1
 for c in C:
  for d in D:E[(int(c)+int(d))%3]+=1
 return V,tuple(E)
M=[''.join(str(int(i==j))for j in range(5)) for i in range(5)]
Mc=[''.join('1'if x=='0'else'0'for x in row)for row in M]
V,E=walk('2','20011','21010','2',M);Vc,Ec=walk('2','20011','21010','2',Mc)
assert V==Vc==(4,4,4) and E==(5,5,5) and Ec==(11,8,11)
report={'status':'PASS','algebraic_cases_all_phase_pairs':checks,'n_max':120,'counterexample':{'n':5,'t':1,'complement_t':4,'m':1,'k':1,'A':'2','B':'20011','C':'21010','D':'2','V':V,'E_original':E,'E_complement_same_labels':Ec},'remainder2_balanced_completion_table_rows':14,'remainder2_missing_outer_base_classes':[[1,2,0,1],[1,2,1,0],[2,1,0,2],[2,1,2,0]]}
# Subtract uniform terms: middle vectors are +e_b for s=1, -e_b for s=2;
# balanced remainder-two core is -e_(b+c). Negative normalized counts are
# not physical counts; restoring the omitted uniform terms recovers them.
def comp(n):
 return [(i,j,n-i-j) for i in range(n+1) for j in range(n-i+1)]
def evaluate(s,a,d,b,c):
 sign=1 if s==1 else -1
 beta=rotate((sign,0,0),b);gamma=rotate((sign,0,0),c)
 v=tuple(a[i]+d[i]+beta[i]+gamma[i] for i in range(3))
 x=conv(a,beta);y=conv(gamma,d);core=rotate((-1,0,0),b+c)
 e=tuple(x[i]+y[i]+core[i] for i in range(3))
 return v,e
saved=json.loads((HERE/'balanced_remainder2_tables.json').read_text())
for row in saved:
 v,e=evaluate(row['s'],row['a'],row['d'],row['b'],row['c'])
 assert list(v)==row['V'] and list(e)==row['E'] and max(v)-min(v)<=1 and max(e)-min(e)<=1
missing=[];found=0
for s,tm in [(1,2),(2,1)]:
 for r,l in itertools.product(range(3),repeat=2):
  good=False
  for a,d,b,c in itertools.product(comp(r or 3),comp(l or 3),range(3),range(3)):
   v,e=evaluate(s,a,d,b,c)
   if max(v)-min(v)<=1 and max(e)-min(e)<=1:good=True;break
  if good:found+=1
  else:missing.append([s,tm,r,l])
assert found==14 and missing==report['remainder2_missing_outer_base_classes']
report['completion_table_regenerated_exhaustively']=True
(HERE/'complement_validation.json').write_text(json.dumps(report,indent=2))
print('PASS complementary signature algebra cases=',checks,'and actual degree-1/degree-4 counterexample')
