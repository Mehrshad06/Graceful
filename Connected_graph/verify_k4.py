"""Verify additive 3-cordiality for all reduced subdivisions of K4."""
from itertools import combinations, product


def subdivide(lengths):
    edges = []
    n = 4
    for (u, v), length in zip(combinations(range(4), 2), lengths):
        for _ in range(length - 1):
            edges.append((u, n))
            u = n
            n += 1
        edges.append((u, v))
    return n, edges


def witness(n, edges):
    earlier = [[] for _ in range(n)]
    for u, v in edges:
        earlier[max(u, v)].append(min(u, v))
    labels = []
    vertices = [0] * 3
    counts = [0] * 3

    def search(v):
        if v == n:
            return max(vertices) - min(vertices) <= 1 and max(counts) - min(counts) <= 1
        for a in range(3):
            if vertices[a] == (n + 2) // 3:
                continue
            added = [(a + labels[u]) % 3 for u in earlier[v]]
            for s in added:
                counts[s] += 1
            labels.append(a)
            vertices[a] += 1
            if max(counts) <= (len(edges) + 2) // 3 and search(v + 1):
                return True
            vertices[a] -= 1
            labels.pop()
            for s in added:
                counts[s] -= 1
        return False

    return labels if search(0) else None


def verify():
    checked = 0
    for lengths in product((1, 2, 3), repeat=6):
        n, edges = subdivide(lengths)
        labels = witness(n, edges)
        if labels is None or len(labels) != n or any(a not in range(3) for a in labels):
            raise ValueError(lengths)
        sums = [(labels[u] + labels[v]) % 3 for u, v in edges]
        for values in (labels, sums):
            freq = [values.count(s) for s in range(3)]
            if max(freq) - min(freq) > 1:
                raise ValueError((lengths, labels))
        checked += 1
    print(f"Verified {checked} of {3**6} reduced subdivisions of K4.")


if __name__ == "__main__":
    verify()
