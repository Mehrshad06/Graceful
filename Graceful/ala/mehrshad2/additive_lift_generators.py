"""Uniform lift generators for every odd s>=21.
The construction uses seven finite residual completions and four 7-point
admissible permutations. Runtime construction performs no search.
"""
from pathlib import Path
from itertools import product
import json
from lift_permutations import admissible,comp,inv,shape
ROOT=Path(__file__).resolve().parent
CERT=ROOT/'results'/'additive_lift_generator_certificate.json'

def psi(s):return tuple(a//2 if a%2==0 else (a+s)//2 for a in range(s))
def to_additive(p):
    s=len(p);ip=inv(psi(s))
    return tuple(s-1-p[ip[x]] for x in range(s))
def from_additive(f):
    s=len(f);ps=psi(s)
    return tuple(s-1-f[ps[a]] for a in range(s))
def is_additive(f):
    s=len(f);h=s//2
    return sorted(f)==list(range(s)) and sorted(i+f[i]-2*h for i in range(s))==list(range(-h,h+1))

def residual_completion(rem):
    sizes=[7+rem,rem];target=set(range(-rem-3,rem+4));perms=[[-1]*z for z in sizes];used=[set(),set()];sums=set()
    def solve():
        if len(sums)==7+2*rem:return True
        best=None
        for b,z in enumerate(sizes):
            for i in range(z):
                if perms[b][i]>=0:continue
                vals=[j for j in range(z) if j not in used[b] and ((i+j-6-rem) if b==0 else (i+j+1-rem)) in target-sums]
                if not vals:return False
                if best is None or len(vals)<len(best[2]):best=(b,i,vals)
        b,i,vals=best
        for j in vals:
            v=i+j-6-rem if b==0 else i+j+1-rem
            perms[b][i]=j;used[b].add(j);sums.add(v)
            if solve():return True
            perms[b][i]=-1;used[b].remove(j);sums.remove(v)
        return False
    assert solve()
    return dict(rem=rem,R=perms[0],S=perms[1])

def make_certificate():
    M=admissible(7);ps=psi(7);target=list(range(7));target[0],target[2]=target[2],target[0];target=tuple(target)
    pairs={comp(inv(b),a):(b,a) for b in M for a in M}
    for p,(b0,a3) in pairs.items():
        q=comp(inv(p),target)
        if q in pairs:
            b2,a1=pairs[q];four=[b0,a3,b2,a1];break
    else:raise AssertionError('missing seven-point swap')
    cert=dict(residuals=[residual_completion(t) for t in range(7)],local_four=four,local_swap=target,source='https://oro.open.ac.uk/49513/1/additiveperms.pdf',scope='The block arrangement is adapted from Theorem 2.1; the uniform transposition and splitting conclusions are proved in PROOFS_uniform_odd_splitting.md.')
    CERT.write_text(json.dumps(cert,indent=2),encoding='utf-8');return cert

def load_certificate():return json.loads(CERT.read_text())

def embed_additive(local,s,cert):
    if s<21 or s%2==0 or not is_additive(local):raise ValueError('odd s>=21 and additive local permutation required')
    k,rem=divmod((s-7)//2,7);h=(s-1)//2
    assert s==14*k+7+2*rem and k>=1
    base=to_additive(tuple(range(7)));F=[-1]*s
    def block(row,col,perm):
        for i,j in enumerate(perm):F[row+i]=col+j
    for i in range(k):
        block(7*i,7*k+rem+7*i,local if i==0 else base)
        block(7*k+7+rem+7*i,7*i,base)
    residual=cert['residuals'][rem]
    block(7*k,14*k+rem,residual['R'])
    block(s-rem,7*k,residual['S'])
    return tuple(F)

def generator_four(s,cert=None):
    cert=cert or load_certificate()
    return tuple(from_additive(embed_additive(to_additive(tuple(p)),s,cert)) for p in cert['local_four'])

def partition_word_uncompressed(s,partition,cert=None):
    """Return left-to-right pairs (b,a) representing products b^-1 a.
    Their product has the desired cycle lengths. At most 2s(s-1) pairs.
    """
    if s<21 or s%2==0 or sum(partition)!=s or any(t<1 for t in partition):raise ValueError('partition of odd s>=21')
    b0,a3,b2,a1=generator_four(s,cert);identity=tuple(range(s));shift=tuple((i+1)%s for i in range(s));word=[];off=0
    for size in partition:
        for i in range(off,off+size-1):
            j=(2*i)%s
            word.extend([(identity,shift)]*j)
            word.extend([(b0,a3),(b2,a1)])
            word.extend([(shift,identity)]*j)
        off+=size
    assert len(word)<=2*s*(s-1)
    return word

def partition_word(s,partition,cert=None):
    """Uniform linear bound: at most 3s-2 pair factors, no search.
    Sort the path edges by their conjugation exponent. Their graph is a
    forest, so their product has the requested cycle types in any order.
    """
    if s<21 or s%2==0 or sum(partition)!=s or any(t<1 for t in partition):raise ValueError('partition of odd s>=21')
    b0,a3,b2,a1=generator_four(s,cert);identity=tuple(range(s));shift=tuple((i+1)%s for i in range(s));exponents=[];off=0
    for size in partition:
        exponents.extend((2*i)%s for i in range(off,off+size-1));off+=size
    if not exponents:return []
    exponents.sort();word=[];last=0
    def add_shift(power):
        power%=s
        if power>s//2:power-=s
        word.extend([(identity,shift)]*power if power>=0 else [(shift,identity)]*(-power))
    for j in exponents:
        add_shift(j-last);word.extend([(b0,a3),(b2,a1)]);last=j
    add_shift(-last)
    assert len(word)<=s+2*(s-len(partition))<=3*s-2
    return word

def split_seed(seed,parts,s,choices,cert=None):
    from permutation_lifts import lift
    if len(parts)!=len(choices):raise ValueError('one partition per base component')
    cert=cert or load_certificate();identity=tuple(range(s));maps=[]
    for r,partition in zip(parts,choices):
        word=partition_word(s,partition,cert)
        if len(word)>r:raise ValueError(f'base half-length {r} too short for {len(word)} pair factors')
        local=[[identity,identity] for _ in range(r)]
        for i,(b,a) in enumerate(reversed(word)):
            local[i][1]=a;local[(i+1)%r][0]=b
        maps.extend(local)
    return lift(seed,parts,s,maps)

if __name__=='__main__':
    cert=make_certificate();checks=0
    for s in range(21,202,2):
        four=generator_four(s,cert);h=s//2;ps=psi(s)
        for p in four:
            assert sorted(p)==list(range(s))
            assert sorted(p[a]-ps[a] for a in range(s))==list(range(-h,h+1));checks+=1
        result=comp(comp(inv(four[0]),four[1]),comp(inv(four[2]),four[3]))
        target=list(range(s));target[0],target[2]=target[2],target[0]
        assert result==tuple(target);checks+=1
    summary=dict(generator_checks=checks,all_passed=True,scope='Every odd s>=21 has the uniform four-permutation generator (0,2). The proof is parameter-uniform; checks s=21..201 supplement it.',proof='documents/proofs/PROOFS_uniform_odd_splitting.md')
    (ROOT/'results'/'uniform_odd_generator_validation.json').write_text(json.dumps(summary,indent=2),encoding='utf-8')
    print(json.dumps(summary,indent=2));print('residuals',cert['residuals'])
