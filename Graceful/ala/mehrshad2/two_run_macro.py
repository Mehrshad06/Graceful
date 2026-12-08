from itertools import permutations
from pathlib import Path
import json
rows=[]
for order in permutations(['L1','L2','S1','S2']):
 if order.index('L1')>order.index('L2'):continue
 starts={};a=b=0
 for x in order:
  starts[x]=(a,b)
  if x[0]=='L':b+=2
  else:a+=1
 A=starts['L2'][0]-starts['L1'][0]-starts['S1'][0]-starts['S2'][0]-1
 B=starts['L2'][1]-starts['L1'][1]-starts['S1'][1]-starts['S2'][1]+1
 row={'order':order,'starts_ar_k_br_1':starts,'two_p_over_r':f'{A}*k+{B}'};rows.append(row)
 print(order,A,B)
Path(r'C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2\results\two_run_D_between_orders.json').write_text(json.dumps(rows,indent=2))
