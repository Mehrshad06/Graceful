"""Independent exact audit. Python 3.10+, standard library only.

Run from any directory: python audit.py
Outputs stay under this review directory. Existing legacy files are read only.
Enumerates every labeled regular n by n binary matrix, including t=0 and t=n.
No graph generation, solver, or results from legacy are used by this solver.
"""
from pathlib import Path
from itertools import combinations
from collections import Counter
import csv
import json
import re
import time

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'results'
OUT.mkdir(exist_ok=True)


def regular_cores(n, t):
    masks = [sum(1 << j for j in c) for c in combinations(range(n), t)]
    degrees = [0] * n
    rows = []
    def visit():
        left = n - len(rows) - 1
        for mask in masks:
            after = [degrees[j] + ((mask >> j) & 1) for j in range(n)]
            if any(d > t or d + left < t for d in after):
                continue
            old = degrees[:]
            degrees[:] = after
            rows.append(mask)
            if len(rows) == n:
                yield tuple(rows)
            else:
                yield from visit()
            rows.pop()
            degrees[:] = old
    yield from visit()


def signatures(rows, n, t):
    """All achievable (ones B, ones C, cut BC), with witness masks."""
    result = {}
    for c in range(1 << n):
        counts = [(row & c).bit_count() for row in rows]
        for b in range(1 << n):
            cut = sum(t - counts[i] if (b >> i) & 1 else counts[i]
                      for i in range(n))
            result.setdefault((b.bit_count(), c.bit_count(), cut), (b, c))
    return result


def claimed(m, n, k, t):
    return not ((t % 2 == 1 and n % 4 == 2 and m % 2 == k % 2 == 1)
                or (t % 4 == 0 and m % 2 == n % 2 == k % 2 == 1))


def solve(m, n, k, t, sigs):
    order, size = m + 2*n + k, n*(m+k+t)
    for (b, c, cut), masks in sigs.items():
        for a in range(m+1):
            for ones in sorted({order//2, (order+1)//2}):
                d = ones - a - b - c
                if not 0 <= d <= k:
                    continue
                e1 = a*(n-b) + (m-a)*b + cut + c*(k-d) + (n-c)*d
                if abs(2*e1-size) <= 1:
                    return (a, *masks, d)
    return None


def verify(m, n, k, rows, witness):
    """Directly build all vertices/edges; independent of counting formulas."""
    a, b, c, d = witness
    labels = ([1]*a + [0]*(m-a) + [(b >> i) & 1 for i in range(n)]
              + [(c >> i) & 1 for i in range(n)] + [1]*d + [0]*(k-d))
    blocks = [[], [], []]
    blocks[0] = [(i, m+j) for i in range(m) for j in range(n)]
    blocks[1] = [(m+i, m+n+j) for i in range(n) for j in range(n)
                 if (rows[i] >> j) & 1]
    blocks[2] = [(m+n+i, m+2*n+j) for i in range(n) for j in range(k)]
    cuts = [sum(abs(labels[u]-labels[v]) for u,v in edges) for edges in blocks]
    sizes = [len(e) for e in blocks]
    e1, q, v1, order = sum(cuts), sum(sizes), sum(labels), len(labels)
    return {'vertex_zero': order-v1, 'vertex_one': v1,
            'edge_zero': q-e1, 'edge_one': e1,
            'delta_K': 2*(cuts[0]+cuts[2])-sizes[0]-sizes[2],
            'delta_G': 2*cuts[1]-sizes[1],
            'cordial': abs(2*v1-order) <= 1 and abs(2*e1-q) <= 1,
            'labels': {name: labels[lo:hi] for name,lo,hi in
                       [('A',0,m), ('B',m,m+n), ('C',m+n,m+2*n),
                        ('D',m+2*n,order)]}}


def examples():
    crown = tuple(31 ^ (1 << i) for i in range(5))
    c6 = (3, 6, 5)
    # A balanced full labeling with delta_K=6, disproving "always +/-2".
    delta6 = verify(1,5,1,crown,(1,1,30,0))
    assert delta6['vertex_one'] == delta6['vertex_zero'] == 6
    assert delta6['delta_K'] == 6
    # The paper's II.B.2.2 prescribed counts, with an actual cordial labeling.
    sigs = signatures(crown,5,4)
    fixed = None
    for (b,c,cut),(bm,cm) in sigs.items():
        if (b,c,2*cut-20) == (2,3,0):
            fixed = verify(2,5,1,crown,(1,bm,cm,1))
            break
    assert fixed and fixed['cordial'] and fixed['delta_K'] == -1
    # Counterexample to the balanced-profile assumption on C6.
    no_balanced_c = [c for c in range(8)
                     if all((row & c).bit_count() == 1 for row in c6)]
    assert no_balanced_c == []
    # Independent exhaustive enumeration for the two smallest illustrations.
    small = {}
    for name,m,n,k,t,rows in [
            ('C6_core',1,3,1,2,c6), ('K55_core',2,5,2,5,(31,)*5),
            ('crown_noncordial',1,5,1,4,crown)]:
        sig = signatures(rows,n,t)
        w = solve(m,n,k,t,sig)
        small[name] = None if w is None else verify(m,n,k,rows,w)
        if w is not None:
            assert small[name]['cordial']
    # Thesis p.71 explicitly printed labeling on its 6-cycle.
    thesis = verify(3,3,3,c6,(3,1,1,1))
    assert thesis['cordial']
    referee_graph = verify(2,5,2,(31,)*5,(1,7,3,1))
    assert referee_graph['cordial']
    return {'delta_K_counterexample': delta6,
            'II_B_2_2_actual_labeling': fixed,
            'C6_balanced_profile_C_masks': no_balanced_c,
            'other_examples': small, 'thesis_p71': thesis,
            'referee_n5_t5_graph_is_cordial': referee_graph}


def brute_force_crosscheck():
    cases = 0
    for n in range(1,4):
        for t in range(n+1):
            for rows in regular_cores(n,t):
                sigs = signatures(rows,n,t)
                for m in (1,2):
                    for k in (1,2):
                        N = m+2*n+k
                        edges = ([(i,m+j) for i in range(m) for j in range(n)]
                                 + [(m+i,m+n+j) for i in range(n) for j in range(n)
                                    if (rows[i] >> j) & 1]
                                 + [(m+n+i,m+2*n+j) for i in range(n) for j in range(k)])
                        direct = False
                        for mask in range(1 << N):
                            if abs(2*mask.bit_count()-N) > 1:
                                continue
                            cut = sum(((mask >> u) ^ (mask >> v)) & 1 for u,v in edges)
                            if abs(2*cut-len(edges)) <= 1:
                                direct = True
                                break
                        assert direct == (solve(m,n,k,t,sigs) is not None)
                        cases += 1
    return {'instances':cases, 'method':'Explicit enumeration of all vertex masks on n<=3, m,k in {1,2}.', 'passed':True}


def main():
    start = time.time()
    counts = Counter()
    matrix_counts = {}
    mismatches = []
    with (OUT/'exhaustive_cases.csv').open('w',newline='',encoding='utf-8') as f:
        writer = csv.writer(f)
        writer.writerow(['m','n','k','t','core_rows_bitmasks','exact_cordial',
                         'paper_prediction','ones_A','mask_B','mask_C','ones_D'])
        for n in range(1,6):
            limit = 7 if n <= 4 else 4
            for t in range(n+1):
                core_count = 0
                for rows in regular_cores(n,t):
                    core_count += 1
                    sigs = signatures(rows,n,t)
                    for m in range(1,limit+1):
                        for k in range(1,limit+1):
                            w = solve(m,n,k,t,sigs)
                            actual = w is not None
                            prediction = claimed(m,n,k,t)
                            if actual:
                                assert verify(m,n,k,rows,w)['cordial']
                            counts['instances'] += 1
                            counts['cordial' if actual else 'noncordial'] += 1
                            if actual != prediction:
                                mismatches.append([m,n,k,t,rows,actual])
                            writer.writerow([m,n,k,t,' '.join(map(str,rows)),
                                             actual,prediction,*(w or ('',)*4)])
                matrix_counts[f'n={n},t={t}'] = core_count
            print(f'n={n}: completed, instances={counts["instances"]}',flush=True)
    # Compare legacy text to classification only. This is NOT a rerun of legacy.
    legacy = ROOT.parent/'legacy'/'ala_cordial_results.txt'
    old = {'instances':0, 'prediction_disagreements':0,
           'status':'Read existing output only; legacy code was not rerun.'}
    pattern = re.compile(r'm=(\d+), n=(\d+), k=(\d+), t=(\d+), G_class=\d+/\d+: (NOT CORDIAL|CORDIAL)')
    for match in pattern.finditer(legacy.read_text(encoding='utf-8')):
        m,n,k,t = map(int,match.groups()[:4])
        actual = match.group(5) == 'CORDIAL'
        old['instances'] += 1
        old['prediction_disagreements'] += actual != claimed(m,n,k,t)
    result = {'bounds':'1<=n<=4: 1<=m,k<=7; n=5: 1<=m,k<=4; 0<=t<=n',
              'enumeration':'All labeled bipartite regular adjacency matrices; no isomorphism reduction.',
              'counts':dict(counts), 'core_counts':matrix_counts,
              'classification_mismatches':mismatches,
              'legacy_output_comparison':old, 'examples':examples(),
              'independent_bruteforce_crosscheck':brute_force_crosscheck(),
              'elapsed_seconds':round(time.time()-start,3),
              'limitation':'Finite exhaustive verification is not a general proof.'}
    (OUT/'audit_results.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
    print(json.dumps({key:result[key] for key in ['counts','classification_mismatches','legacy_output_comparison','elapsed_seconds']},indent=2))


if __name__ == '__main__':
    main()
