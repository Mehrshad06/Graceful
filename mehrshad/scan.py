import re,sys
def blocks(path,n):
    t=open(path,encoding='utf-8',errors='replace').read()
    for b in re.split(r'-+ answer \d+ -+',t)[1:]:
        mA=re.search(r'A\s*=\s*(-?\d+)',b); mB=re.search(r'B\s*=\s*(-?\d+)',b)
        mU=re.search(r'u:\s*([-\d ]+)',b); mV=re.search(r'v:\s*([-\d ]+)',b)
        if not(mA and mB and mU and mV): continue
        A=int(mA.group(1));B=int(mB.group(1))
        U=[int(x) for x in mU.group(1).split()][:n]; V=[int(x) for x in mV.group(1).split()][:n]
        yield A,U,V,B
def consec(xs):
    s=sorted(xs); return all(s[i+1]-s[i]==1 for i in range(len(s)-1))
for n in (3,4,5):
    print(f"=== n={n} ===")
    best=[]
    for A,U,V,B in blocks(f'output/{n}.txt',n):
        su,sv=sorted(U),sorted(V)
        # score structure: consecutive runs in u or v, small v
        vconsec=consec(V); uconsec=consec(U)
        # u has a long consecutive run?
        run=max((sum(1 for k in range(i,len(su)) if su[k]==su[i]+(k-i)) ) for i in range(len(su)))
        if vconsec or uconsec or run>=n-1:
            best.append((run,A,U,V,B,vconsec,uconsec))
    best.sort(reverse=True)
    for run,A,U,V,B,vc,uc in best[:4]:
        print(f" A={A} u(sorted)={sorted(U)} v(sorted)={sorted(V)} B={B}  urun={run} vconsec={vc} uconsec={uc}")
