"""Report proved degree ranges without presenting unknown cases as negatives."""
import argparse,json
p=argparse.ArgumentParser();p.add_argument('n',type=int);p.add_argument('--t',type=int);a=p.parse_args()
if a.n<1 or(a.t is not None and not 1<=a.t<=a.n):p.error('n>=1 and 1<=t<=n required')
general=sorted({x for x in [1,2,3,a.n-3,a.n-2,a.n-1,a.n]if 1<=x<=a.n})
covered=list(range(1,a.n+1))if a.n<=10 else general
result={'n':a.n,'all_core_and_outer_sizes_proved_degrees':covered,'remaining_unrestricted_degrees':[x for x in range(1,a.n+1)if x not in covered],'negative_graph_claimed':False}
if a.t is not None:result.update({'t':a.t,'status':'PROVED_FOR_ALL_CORES_AND_POSITIVE_OUTER_SIZES'if a.t in covered else'NOT_ESTABLISHED_BY_THIS_PROJECT'})
print(json.dumps(result,indent=2))
