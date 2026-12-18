"""Research checks, not a proof of the general Ala(2,G,2) claim."""
from pathlib import Path
import json

ROOT=Path(__file__).resolve().parents[1]

def sequences(length, maximum, total, low=0, prefix=()):
    if length==0:
        if total==0:
            yield prefix
        return
    for v in range(low,min(maximum,total//length)+1):
        if v+(length-1)*maximum<total:
            continue
        yield from sequences(length-1,maximum,total-v,v,prefix+(v,))

def subset_sums(values):
    dp=[{0}]+[set() for _ in values]
    for i,v in enumerate(values):
        for size in range(i+1,0,-1):
            dp[size].update(x+v for x in dp[size-1])
    return dp

def check_weight_lemma(max_r=9):
    tested=0
    for r in range(1,max_r+1):
        for t in range(r+1):
            for values in sequences(2*r,t,r*t):
                tested+=1
                dp=subset_sums(values)
                balanced=any(2*h==r*t for h in dp[r])
                buffered=any(abs(2*h-(r-1)*t) in (0,2) for h in dp[r-1])
                if not (balanced or buffered):
                    result={'candidate_lemma':False,'r':r,'t':t,
                            'weights':values,'tested':tested,
                            'status':'Counterexample to a proposed sufficient numerical lemma, not to the Ala graph theorem.'}
                    (ROOT/'results/base22_weight_lemma.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
                    print(result,flush=True)
                    return result
        print('r completed',r,'sequences',tested,flush=True)
    result={'tested':tested,'r_max':max_r,'no_counterexample':True,'proof':False}
    (ROOT/'results/base22_weight_lemma.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    return result

def arbitrary_core_cordial(rows,n):
    q=4*n+sum(row.bit_count() for row in rows)
    full=(1<<n)-1
    for b in range(1<<n):
        nb=b.bit_count()
        for c in range(1<<n):
            nc=c.bit_count()
            core=sum((row & (full ^ c if (b>>i)&1 else c)).bit_count() for i,row in enumerate(rows))
            s=n+2-nb-nc
            for a in range(max(0,s-2),min(2,s)+1):
                d=s-a
                edge=cut=core+a*(n-nb)+(2-a)*nb+nc*(2-d)+(n-nc)*d
                if abs(2*edge-q)<=1:
                    return True
    return False

def check_arbitrary_cores(n=4):
    full=(1<<n)-1
    for code in range(1<<(n*n)):
        rows=tuple((code>>(n*i))&full for i in range(n))
        if not arbitrary_core_cordial(rows,n):
            return {'n':n,'rows':rows,'noncordial_arbitrary_core':True,'matrices_tested':code+1}
    return {'n':n,'all_arbitrary_cores_cordial':True,'matrices_tested':1<<(n*n)}

if __name__=='__main__':
    print(check_weight_lemma())
    print(check_arbitrary_cores())
