"""Independent witness checking and exact counting through the partition identity."""
import csv
import itertools
import json
import math
from pathlib import Path

root = Path(__file__).resolve().parent
records = [json.loads(line) for line in (root / "counterexample_candidates.jsonl").read_text().splitlines()]
def direct_counts(graph, labels):
    n = graph["n"]
    assert len(labels) == n and all(a in (0, 1, 2) for a in labels)
    assert len(graph["edges"]) == len(set(map(tuple, graph["edges"])))
    vertex_counts = [labels.count(a) for a in range(3)]
    edge_counts = [0, 0, 0]
    adjacency = [[] for _ in range(n)]
    for u, v in graph["edges"]:
        assert 0 <= u < v < n
        edge_counts[(labels[u] + labels[v]) % 3] += 1
        adjacency[u].append(v)
        adjacency[v].append(u)
    seen = {0}
    stack = [0]
    while stack:
        for v in adjacency[stack.pop()]:
            if v not in seen:
                seen.add(v)
                stack.append(v)
    assert len(seen) == n
    assert max(vertex_counts) - min(vertex_counts) <= 1
    assert max(edge_counts) - min(edge_counts) <= 1
    return vertex_counts, edge_counts

def exact_count(graph):
    n = graph["n"]
    adjacency = [0] * n
    degrees = [0] * n
    for u, v in graph["edges"]:
        adjacency[u] |= 1 << v
        adjacency[v] |= 1 << u
        degrees[u] += 1
        degrees[v] += 1
    # Q(A) = 3 e(A) - sum of degrees in A.
    values = [0] * (1 << n)
    for mask in range(1, 1 << n):
        bit = mask & -mask
        u = bit.bit_length() - 1
        rest = mask ^ bit
        values[mask] = values[rest] + 3 * (adjacency[u] & rest).bit_count() - degrees[u]
    sizes = [(n + 2) // 3, (n + 1) // 3, n // 3]
    good = total = 0
    full = (1 << n) - 1
    for first in itertools.combinations(range(n), sizes[0]):
        a = sum(1 << i for i in first)
        remaining = [i for i in range(n) if not (a >> i) & 1]
        qa = values[a]
        for second in itertools.combinations(remaining, sizes[1]):
            b = sum(1 << i for i in second)
            qb, qc = values[b], values[full ^ a ^ b]
            total += 1
            good += max(qa, qb, qc) - min(qa, qb, qc) <= 1
    assert total == math.comb(n, sizes[0]) * math.comb(n - sizes[0], sizes[1])
    # All permutations of the three class sizes have identical success rates.
    return good, total

rows = []
for index, graph in enumerate(records):
    vc, ec = direct_counts(graph, graph["labels"])
    row = {"index": index, "n": graph["n"], "m": len(graph["edges"]),
           "sample_hits": graph["sample_hits"], "vertex_counts": vc, "edge_counts": ec}
    if graph["n"] <= 15:
        good, total = exact_count(graph)
        assert good > 0
        row.update(exact_good_fixed_sizes=good, exact_total_fixed_sizes=total,
                   exact_probability=good / total)
        print(index, graph["n"], good, total, flush=True)
    rows.append(row)
(root / "counterexample_validation.json").write_text(json.dumps(rows, indent=2), encoding="utf8")
print("Independently verified witnesses:", len(rows))
