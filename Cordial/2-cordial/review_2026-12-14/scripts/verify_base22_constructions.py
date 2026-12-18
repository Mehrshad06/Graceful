"""Check explicit proven constructions. No assertion for arbitrary t.

Verified families: t=0, t=1, t=2, t=n-1, t=n, and the extension
from an already cordial core. The report explains the proofs.
"""
from pathlib import Path
import json
import runpy

ROOT=Path(__file__).resolve().parents[1]
verify=runpy.run_path(str(Path(__file__).with_name('audit.py')))['verify']

def partitions(n,low=2):
    if n==0:
        yield ()
    for r in range(low,n+1):
        for tail in partitions(n-r,r):
            yield (r,)+tail

def cycle_construction(parts):
    n=sum(parts)
    odd=[i for i,r in enumerate(parts) if r%2]
    special=odd.pop() if n%2 else None
    paired={}
    for i in range(0,len(odd),2):
        paired[odd[i]]='minus'
        paired[odd[i+1]]='complement-plus'
    rows=[]; bm=cm=0; offset=0
    for index,r in enumerate(parts):
        s=r//2
        if r%2==0:
            pattern='1100'*s
        elif index==special:
            pattern='1100'*s+'00'
        elif paired[index]=='minus':
            pattern='1100'*(s-1)+'111000'
        else:
            original='1100'*s+'10'
            pattern=''.join('1' if x=='0' else '0' for x in original)
        assert len(pattern)==2*r
        for i in range(r):
            rows.append((1<<(offset+i)) | (1<<(offset+(i-1)%r)))
            bm |= int(pattern[2*i]) << (offset+i)
            cm |= int(pattern[2*i+1]) << (offset+i)
        offset+=r
    witness=(2 if n%2 else 1,bm,cm,1)
    result=verify(2,n,2,tuple(rows),witness)
    assert result['cordial'], (parts,result)
    assert result['vertex_one']==result['vertex_zero']==n+2
    assert result['edge_one']==result['edge_zero']==3*n
    return result

def matching_construction(n):
    patterns=['00','01','10','11']*(n//4)
    patterns += {0:[],1:['01'],2:['00','01'],3:['00','01','11']}[n%4]
    bm=sum(int(p[0])<<i for i,p in enumerate(patterns))
    cm=sum(int(p[1])<<i for i,p in enumerate(patterns))
    witness=(1,bm,cm,2 if n%4==2 else 1)
    result=verify(2,n,2,tuple(1<<i for i in range(n)),witness)
    assert result['cordial'], (n,result)
    return result

def complete_construction(n):
    b=(n+1)//2;c=n//2
    return verify(2,n,2,((1<<n)-1,)*n,(1,(1<<b)-1,(1<<c)-1,1))

def crown_construction(n):
    if n%4==0:
        b=c=n//2; overlap=n//4; a=d=1
    elif n%4==1:
        b=(n+1)//2;c=(n-1)//2;overlap=(n-1)//4;a=d=1
    elif n%4==2:
        b=n//2-1;c=n//2;overlap=(n-2)//4;a=1;d=2
    else:
        b=c=(n-1)//2;overlap=(n-3)//4;a=2;d=1
    B=set(range(b)); C=set(range(overlap))|set(range(b,b+c-overlap))
    assert len(B)==b and len(C)==c and len(B&C)==overlap and all(i<n for i in B|C)
    full=(1<<n)-1
    rows=tuple(full^(1<<i) for i in range(n))
    bm=sum(1<<i for i in B);cm=sum(1<<i for i in C)
    result=verify(2,n,2,rows,(a,bm,cm,d))
    assert result['cordial'], (n,result)
    return result

def main():
    cycle_cases=0
    examples={}
    for n in range(2,19):
        for parts in partitions(n):
            result=cycle_construction(parts)
            cycle_cases+=1
            if parts in ((3,),(2,3),(3,3),(3,3,3),(3,5)):
                examples[str(parts)]=result
    for n in range(1,101):
        assert matching_construction(n)['cordial']
        assert complete_construction(n)['cordial']
        assert crown_construction(n)['cordial']
        result=verify(2,n,2,(0,)*n,(1,(1<<((n+1)//2))-1,(1<<(n//2))-1,1))
        assert result['cordial']
    summary={'general_arbitrary_t_proof':False,
             'cycle_component_partitions_tested':cycle_cases,
             'cycle_bound':'2 <= n <= 18; all integer partitions of n into parts >= 2',
             'other_explicit_construction_cases':400,'other_bound':'1 <= n <= 100',
             'passed':True,'cycle_examples':examples}
    (ROOT/'results/base22_construction_checks.json').write_text(json.dumps(summary,ensure_ascii=False,indent=2),encoding='utf-8')
    print({k:v for k,v in summary.items() if k!='cycle_examples'})

if __name__=='__main__':
    main()
