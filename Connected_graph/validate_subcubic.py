"""Check graph6/witness pairs independently, then preserve them in gzip files."""
import gzip
from contextlib import nullcontext
import hashlib
import json
from pathlib import Path

root = Path(__file__).resolve().parent
workspace = root.parent
results = []
for n in (11, 12, 13, 14):
    path = workspace / "work" / f"subcubic{n}.witnesses.txt"
    count = 0
    digest = hashlib.sha256()
    destination = root / f"subcubic{n}.witnesses.txt.gz"
    source_context = path.open("rb") if path.exists() else gzip.open(destination, "rb")
    archive_context = gzip.open(destination, "wb") if path.exists() else nullcontext(None)
    with source_context as source, archive_context as archive:
        for raw in source:
            digest.update(raw)
            if archive is not None:
                archive.write(raw)
            encoded, first, second = raw.decode("ascii").split()
            assert ord(encoded[0]) - 63 == n
            adjacency = [[] for _ in range(n)]
            edges = []
            bit = 0
            for j in range(1, n):
                for i in range(j):
                    present = ((ord(encoded[1 + bit // 6]) - 63) >> (5 - bit % 6)) & 1
                    edges.append((i, j, present))
                    if present:
                        adjacency[i].append(j)
                        adjacency[j].append(i)
                    bit += 1
            assert max(map(len, adjacency)) <= 3
            for complement, text in enumerate((first, second)):
                labels = [int(a) for a in text]
                assert len(labels) == n and all(a in (0, 1, 2) for a in labels)
                vc = [labels.count(c) for c in range(3)]
                ec = [0, 0, 0]
                adj = [[] for _ in range(n)]
                for i, j, present in edges:
                    if bool(present) != bool(complement):
                        ec[(labels[i] + labels[j]) % 3] += 1
                        adj[i].append(j)
                        adj[j].append(i)
                seen = {0}
                stack = [0]
                while stack:
                    for j in adj[stack.pop()]:
                        if j not in seen:
                            seen.add(j)
                            stack.append(j)
                assert len(seen) == n
                assert max(vc) - min(vc) <= 1
                assert max(ec) - min(ec) <= 1
            count += 1
    results.append({"n": n, "graph_pairs": count, "verified_witnesses": 2 * count,
                    "gzip_file": destination.name, "uncompressed_sha256": digest.hexdigest(),
                    "gzip_sha256": hashlib.sha256(destination.read_bytes()).hexdigest()})
    print(n, count, "pairs verified", flush=True)
(root / "subcubic_validation.json").write_text(json.dumps(results, indent=2), encoding="utf8")

