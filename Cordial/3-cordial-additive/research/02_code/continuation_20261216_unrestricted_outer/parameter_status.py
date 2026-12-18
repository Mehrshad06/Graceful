"""Parameter-wide proof status; an open family is never a negative graph."""
import argparse,json
from universal_outer import sufficient_bound
def status(n,t,m,k):
    if min(n,m,k)<1 or not 1<=t<=n:raise ValueError('positive sizes, 1<=t<=n')
    d=min(t,n-t)
    if d<=3:return {'status':'PROVED_FOR_EVERY_CORE','reason':'previous unconditional degree family'}
    if n<=10:return {'status':'PROVED_FOR_EVERY_CORE','reason':'previous complete finite core-class certification'}
    bound=sufficient_bound(n,t)
    if min(m,k)>=bound:return {'status':'PROVED_FOR_EVERY_CORE','reason':'unrestricted outer theorem','sufficient_outer_bound':bound}
    return {'status':'OPEN_FOR_THE_ALL_CORE_FAMILY','reason':'an individual core may have a complete positive certificate','not_a_negative_graph':True,'sufficient_outer_bound':bound}
if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__)
    for name in ['n','t','m','k']:p.add_argument(name,type=int)
    a=p.parse_args();print(json.dumps(status(a.n,a.t,a.m,a.k)))
