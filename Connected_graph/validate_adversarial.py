"""Recount adversarial records using internal-edge tables, without degree sums."""
import argparse
import itertools
import json
from pathlib import Path

root = Path(__file__).resolve().parent
parser = argparse.ArgumentParser()
parser.add_argument("--input", default="adversarial_candidates.jsonl")
parser.add_argument("--output", default="adversarial_validation.json")
args = parser.parse_args()
records = [json.loads(line) for line in (root / args.input).read_text().splitlines()]
results = []
for index, graph in enumerate(records):
    n = graph["n"]
    adjacency = [0] * n
    edge_set = set(map(tuple, graph["edges"]))
    assert len(edge_set) == len(graph["edges"])
    for u, v in graph["edges"]:
        assert 0 <= u < v < n
        adjacency[u] |= 1 << v
        adjacency[v] |= 1 << u
    labels = graph["labels"]
    vc = [labels.count(i) for i in range(3)]
    ec = [0, 0, 0]
    for u, v in edge_set:
        ec[(labels[u] + labels[v]) % 3] += 1
    assert max(vc) - min(vc) <= 1 and max(ec) - min(ec) <= 1
    seen = 1
    while True:
        old = seen
        for i in range(n):
            if seen >> i & 1:
                seen |= adjacency[i]
        if seen == old:
            break
    assert seen == (1 << n) - 1
    inside = [0] * (1 << n)
    for mask in range(1, 1 << n):
        bit = mask & -mask
        u = bit.bit_length() - 1
        rest = mask ^ bit
        inside[mask] = inside[rest] + (adjacency[u] & rest).bit_count()
    good = total = 0
    full = (1 << n) - 1
    sizes = [(n + 2) // 3, (n + 1) // 3, n // 3]
    for first in itertools.combinations(range(n), sizes[0]):
        a = sum(1 << i for i in first)
        remaining = [i for i in range(n) if not (a >> i) & 1]
        for second in itertools.combinations(remaining, sizes[1]):
            b = sum(1 << i for i in second)
            c = full ^ a ^ b
            e0 = inside[a] + inside[b | c] - inside[b] - inside[c]
            e1 = inside[c] + inside[a | b] - inside[a] - inside[b]
            e2 = inside[b] + inside[a | c] - inside[a] - inside[c]
            good += max(e0, e1, e2) - min(e0, e1, e2) <= 1
            total += 1
    assert good == graph["exact_solutions_fixed_sizes"]
    assert total == graph["exact_partitions_fixed_sizes"]
    degrees = [mask.bit_count() for mask in adjacency]
    defects = [(i, degree % 3) for i, degree in enumerate(degrees) if degree % 3]
    if len(edge_set) % 3 == 0 and sorted(residue for _, residue in defects) == [1, 2]:
        assert labels[defects[0][0]] == labels[defects[1][0]]
    results.append({"record": index, "n": n, "m": len(edge_set),
                    "exact_good": good, "exact_total": total,
                    "degrees": degrees, "degree_defects": defects,
                    "vertex_counts": vc, "edge_counts": ec})
    if index == len(records) - 1:
        print("Validated records:", len(records), flush=True)
(root / args.output).write_text(json.dumps(results, indent=2), encoding="utf8")

