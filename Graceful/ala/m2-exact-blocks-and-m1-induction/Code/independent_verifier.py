"""Verify an Ala graph from labels and explicit core edges, using stdlib only."""
import argparse
import json
from collections import Counter
from pathlib import Path


def verify(data, expected_r=None, expected_s=None):
    if not isinstance(data, dict):
        return {'status': 'FAIL', 'errors': ['Input must be an object']}
    errors = []
    layers = {name: data.get(name) for name in 'ABCD'}
    if any(not isinstance(v, list) or not v for v in layers.values()):
        return {'status': 'FAIL', 'errors': ['Four nonempty label lists required']}
    if any(type(x) is not int for v in layers.values() for x in v):
        return {'status': 'FAIL', 'errors': ['Labels must be integers, excluding bool']}
    A, B, C, D = [layers[k] for k in 'ABCD']
    if len(B) != len(C):
        errors.append('B and C sizes differ')
    core = data.get('core_edges')
    if not isinstance(core, list):
        return {'status': 'FAIL', 'errors': errors + ['Explicit core_edges required']}
    pairs = []
    for edge in core:
        if (not isinstance(edge, list) or len(edge) != 2 or
                any(type(x) is not int for x in edge) or
                not 0 <= edge[0] < len(B) or not 0 <= edge[1] < len(C)):
            errors.append('Invalid core edge endpoint')
        else:
            pairs.append(tuple(edge))
    if errors:
        return {'status': 'FAIL', 'errors': errors}
    if len(set(pairs)) != len(pairs):
        errors.append('Repeated core edge')
    adj = {('B', i): [] for i in range(len(B))}
    adj.update({('C', i): [] for i in range(len(C))})
    for i, j in pairs:
        adj['B', i].append(('C', j))
        adj['C', j].append(('B', i))
    if any(len(v) != 2 for v in adj.values()):
        errors.append('Core is not 2-regular on every vertex')
    cycles = []
    if not errors:
        seen = set()
        for start in adj:
            if start in seen:
                continue
            walk, previous, current = [], None, start
            while current not in seen:
                seen.add(current)
                walk.append(current)
                nxt = next((v for v in adj[current] if v != previous), None)
                previous, current = current, nxt
            if current != start or len(walk) < 4 or len(walk) % 2:
                errors.append('Invalid simple even cycle')
            cycles.append([{'vertex': f'{a}{i}', 'label': layers[a][i]} for a, i in walk])
    lengths = sorted(map(len, cycles))
    if expected_r is not None and expected_s is not None:
        if lengths != [4] * expected_r + [6] * expected_s:
            errors.append('Cycle decomposition differs from expected rC4 + sC6')
    # Complete outer joins are defined and generated here, independently of the producer.
    edges = {'AB': [(('A', i), ('B', j)) for i in range(len(A)) for j in range(len(B))],
             'BC': [(('B', i), ('C', j)) for i, j in pairs],
             'CD': [(('C', i), ('D', j)) for i in range(len(C)) for j in range(len(D))]}
    q = sum(map(len, edges.values()))
    labels = [x for v in layers.values() for x in v]
    if len(set(labels)) != len(labels):
        errors.append('Global vertex label collision')
    if any(x < 0 or x > q for x in labels):
        errors.append('Vertex label outside [0,q]')
    differences = {k: sorted(abs(layers[a][i] - layers[b][j]) for (a, i), (b, j) in E)
                   for k, E in edges.items()}
    counts = Counter(x for group in differences.values() for x in group)
    missing = [d for d in range(1, q + 1) if counts[d] == 0]
    repeated = {d: c for d, c in counts.items() if c > 1}
    if missing or repeated or set(counts) != set(range(1, q + 1)):
        errors.append('Edge differences are not exactly 1..q')
    return dict(status='FAIL' if errors else 'PASS', errors=errors, q=q,
                sizes={a: len(v) for a, v in layers.items()}, cycle_lengths=lengths,
                cycles=cycles, differences=differences, missing=missing, repeated=repeated,
                complete_AB_edges=len(edges['AB']), complete_CD_edges=len(edges['CD']))


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('input')
    parser.add_argument('--r', type=int)
    parser.add_argument('--s', type=int)
    parser.add_argument('--output')
    args = parser.parse_args()
    result = verify(json.loads(Path(args.input).read_text(encoding='utf-8-sig')), args.r, args.s)
    text = json.dumps(result, indent=2, ensure_ascii=False)
    if args.output:
        Path(args.output).write_text(text, encoding='utf8')
    print(result['status'], 'q =', result.get('q'), result['errors'])
    raise SystemExit(result['status'] != 'PASS')
