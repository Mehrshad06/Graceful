#!/usr/bin/env python3
# Independent cross-check (pure Python, no shared code with the C++ constructor
# or its verifier) of entries in ala_general_3cordial_labelings.txt.
# Rebuilds every edge of Ala(m,G,v) from scratch and checks 3-cordiality.
import re, sys, random

def balanced(counts):
    return max(counts) - min(counts) <= 1

def check_entry(m, n, v, core_rows, A, B, C, D):
    assert len(A) == m and len(B) == n and len(C) == n and len(D) == v
    # vertex classes
    vc = [0, 0, 0]
    for x in A + B + C + D:
        vc[x] += 1
    # edge classes
    ec = [0, 0, 0]
    # E_AB complete
    for a in A:
        for b in B:
            ec[(a + b) % 3] += 1
    # E_BC core (rows over B, cols over C)
    for i in range(n):
        row = core_rows[i]
        for j in range(n):
            if row[j] == '1':
                ec[(B[i] + C[j]) % 3] += 1
    # E_CD complete
    for c in C:
        for d in D:
            ec[(c + d) % 3] += 1
    return balanced(vc), balanced(ec), vc, ec

def parse(path, sample=300, seed=0):
    with open(path) as f:
        text = f.read()
    # split into blocks starting with "m="
    blocks = re.split(r'\n(?=m=\d)', text)
    entries = []
    for blk in blocks:
        mh = re.match(r'm=(\d+), n=(\d+), v=(\d+), t=(\d+), G_class=(\d+): (\S+)', blk)
        if not mh:
            continue
        m, n, v, t, gc = map(int, mh.groups()[:5])
        verdict = mh.group(6)
        if verdict != '3-CORDIAL':
            continue
        cm = re.search(r'core \(rows B, cols C\): (.+)', blk)
        lm = re.search(r'A=(\d*) B=(\d+) C=(\d+) D=(\d*)', blk)
        if not cm or not lm:
            continue
        rows = cm.group(1).strip().split(' / ')
        A = [int(x) for x in lm.group(1)]
        B = [int(x) for x in lm.group(2)]
        C = [int(x) for x in lm.group(3)]
        D = [int(x) for x in lm.group(4)]
        entries.append((m, n, v, t, gc, rows, A, B, C, D))
    random.seed(seed)
    if len(entries) > sample:
        entries = random.sample(entries, sample)
    ok = 0
    fail = 0
    for (m, n, v, t, gc, rows, A, B, C, D) in entries:
        vb, eb, vc, ec = check_entry(m, n, v, rows, A, B, C, D)
        if vb and eb:
            ok += 1
        else:
            fail += 1
            print(f"FAIL m={m} n={n} v={v} t={t} gc={gc} vc={vc} ec={ec}")
    print(f"checked {ok+fail} entries: PASS={ok} FAIL={fail}")
    return fail == 0

if __name__ == '__main__':
    path = sys.argv[1] if len(sys.argv) > 1 else 'ala_general_3cordial_labelings.txt'
    sample = int(sys.argv[2]) if len(sys.argv) > 2 else 300
    ok = parse(path, sample)
    sys.exit(0 if ok else 1)
