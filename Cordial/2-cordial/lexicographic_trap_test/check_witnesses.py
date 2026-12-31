"""Directly check actual edge counts and symmetric potentials for every move."""
from collections import Counter
from pathlib import Path
import json
import sys

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'all_t_simultaneous_swap'))
from local_search import neighbors

def metrics(rows,S,T):
    n=len(rows)
    rb=[(row&T).bit_count() for row in rows]
    sc=[sum(row>>j&1 for i,row in enumerate(rows) if S>>i&1) for j in range(n)]
    h=sum(rb[i] for i in range(n) if S>>i&1)
    phiR=sum(x*x for x in rb);phiC=sum(x*x for x in sc)
    return h,phiR,phiC,rb,sc

def verify(record,require_trap=True):
    rows=record['rows'];n=len(rows);t=record['t'];p=record['p'];r=record['r']
    S=(1<<p)-1;T=(1<<r)-1;target=record['hstar']
    h,phiR,phiC,rb,sc=metrics(rows,S,T);energy=phiR+phiC
    assert h==record['h']
    assert all(row.bit_count()==t for row in rows)
    assert all(sum(row>>j&1 for row in rows)==t for j in range(n))
    R=[sum(rb[i] for i,row in enumerate(rows) if row>>j&1) for j in range(n)]
    C=[sum(sc[j] for j in range(n) if row>>j&1) for row in rows]
    improvements=[];neutral_negative=[];hist=Counter();count=0
    for nextS,nextT,delta,move in neighbors(rows,S,T):
        newh,newR,newC,_,_=metrics(rows,nextS,nextT)
        assert newh==h+delta
        deltaR=deltaC=0
        if move[0] in ('B','BC'):
            i,i0=move[1:3]
            overlap=(rows[i]&rows[i0]).bit_count()
            deltaC=2*(C[i0]-C[i]+t-overlap)
        if move[0] in ('C','BC'):
            j,j0=move[1:3] if move[0]=='C' else move[3:5]
            overlap=sum((row>>j&1) and (row>>j0&1) for row in rows)
            deltaR=2*(R[j0]-R[j]+t-overlap)
        assert deltaR==newR-phiR and deltaC==newC-phiC
        nextenergy=newR+newC
        if (abs(newh-target),nextenergy)<(abs(h-target),energy):
            improvements.append({'move':move,'S':nextS,'T':nextT,'h':newh,'phiR':newR,'phiC':newC,
                                 'psi':nextenergy,'delta_h':delta,'delta_psi':nextenergy-energy})
        if newh==h and nextenergy<energy:
            neutral_negative.append(improvements[-1])
        if abs(newh-target)==abs(h-target):hist[move[0],delta,nextenergy-energy]+=1
        count+=1
    if require_trap:assert not improvements,(n,t,record.get('full_equal_distance'),improvements[:1])
    return {'status':'PASS','n':n,'t':t,'h':h,'hstar':target,'rows':rows,'row_counts':rb,
            'column_counts':sc,'phiR':phiR,'phiC':phiC,'psi':energy,'moves_checked':count,
            'lex_improvements':improvements,'neutral_negative':neutral_negative,
            'equal_distance_histogram':[{'kind':a,'delta_h':b,'delta_psi':c,'count':v} for (a,b,c),v in sorted(hist.items())]}

def main():
    old=json.loads((ROOT.parent/'no_local_trap_attack/counterexample_certificates.json').read_text(encoding='utf-8'))['canonical']
    old_result=verify(old,False)
    assert old_result['lex_improvements']
    cases=[]
    for path in ROOT.glob('*.json'):
        data=json.loads(path.read_text(encoding='utf-8'))
        if not isinstance(data,dict) or 'records' not in data:continue
        for item in data['records']:
            if item.get('meaning')=='SAT':
                result=verify(item,False)
                if item['full_equal_distance'] and item.get('simultaneous_energy'):
                    assert not result['lex_improvements']
                cases.append({'source':path.name,'record':item,'check':result})
    output={'status':'PASS','old_trap':old_result,'sat_checks':cases}
    (ROOT/'witness_checks.json').write_text(json.dumps(output,indent=2),encoding='utf-8')
    print(json.dumps({'old_phiR':old_result['phiR'],'old_phiC':old_result['phiC'],'old_psi':old_result['psi'],
                      'old_lex_improvements':len(old_result['lex_improvements']),
                      'old_neutral_improvements':len(old_result['neutral_negative']),'sat_cases':len(cases)}))

if __name__=='__main__':main()
