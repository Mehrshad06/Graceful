from itertools import combinations_with_replacement as comb
def small():
 for q in range(2,6):
  for a in comb(range(1,5),q):
   n=sum(a)
   if n<8:continue
   rows=[tuple(i for i in range(q) if x>>i&1)for x in range(1,2**q)]
   rows=[r for r in rows if sum(a[i]for i in r)==4]
   def dfs(pos,left,deg,out):
    if max(deg)>left:return
    if not left:
     if len({tuple(j for j,r in enumerate(out) if i in r)for i in range(q)})==q:
      yield a,out
     return
    for j in range(pos,len(rows)):
     if all(deg[i]for i in rows[j]):
      yield from dfs(j,left-1,[d-(i in rows[j])for i,d in enumerate(deg)],out+[rows[j]])
   yield from dfs(0,n,[4]*q,[])
if __name__=='__main__':
 from collections import Counter
 print(Counter(a for a,r in small()))
