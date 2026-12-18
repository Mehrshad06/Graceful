"use strict";

// The first three vertices form the designated vertex cover.
function makeGraph(core, sizes) {
  const neighbors = [[], [], []];
  const pairs = [[0, 1], [0, 2], [1, 2]];
  pairs.forEach(([u, v], i) => {
    if (core & (1 << i)) neighbors[v].push(u);
  });
  for (let mask = 1; mask <= 7; mask++) {
    const type = [0, 1, 2].filter(v => mask & (1 << v));
    for (let j = 0; j < sizes[mask - 1]; j++) neighbors.push(type);
  }
  return neighbors;
}

function connected(earlier) {
  const adj = earlier.map(xs => xs.slice());
  earlier.forEach((xs, v) => xs.forEach(u => adj[u].push(v)));
  const seen = new Set([0]);
  for (const v of seen) for (const u of adj[v]) seen.add(u);
  return seen.size === adj.length;
}

let state = 85319;
function sampleIndex(size) {
  state = (Math.imul(1664525, state) + 1013904223) >>> 0;
  return Math.floor((state / 4294967296) * size);
}

function witness(earlier) {
  const trial = earlier.map((_, i) => i % 3);
  for (let k = 0; k < 80; k++) {
    for (let i = trial.length - 1; i > 0; i--) {
      const j = sampleIndex(i + 1);
      [trial[i], trial[j]] = [trial[j], trial[i]];
    }
    if (verify(earlier, trial)) return trial;
  }
  const m = earlier.reduce((s, xs) => s + xs.length, 0);
  const n = earlier.length;
  const f = Array(n).fill(0), vc = [0, 0, 0], ec = [0, 0, 0];
  function visit(v) {
    if (v === n) return balanced(vc) && balanced(ec);
    for (let a = 0; a < 3; a++) {
      if (vc[a] >= Math.ceil(n / 3)) continue;
      f[v] = a;
      vc[a]++;
      for (const u of earlier[v]) ec[(a + f[u]) % 3]++;
      if (Math.max(...ec) <= Math.ceil(m / 3) && visit(v + 1)) return true;
      for (const u of earlier[v]) ec[(a + f[u]) % 3]--;
      vc[a]--;
    }
    return false;
  }
  return visit(0) ? f : null;
}

function balanced(xs) {
  return Math.max(...xs) - Math.min(...xs) <= 1;
}

function verify(earlier, f) {
  if (!f || f.length !== earlier.length || !f.every(a => [0, 1, 2].includes(a))) return false;
  const vc = [0, 0, 0], ec = [0, 0, 0];
  f.forEach((a, v) => {
    vc[a]++;
    for (const u of earlier[v]) ec[(a + f[u]) % 3]++;
  });
  return balanced(vc) && balanced(ec);
}

let checked = 0;
for (let code = 0; code < 4 ** 7; code++) {
  const sizes = Array.from({length: 7}, (_, i) => (code >> (2 * i)) & 3);
  for (let core = 0; core < 8; core++) {
    const g = makeGraph(core, sizes);
    if (!connected(g)) continue;
    if (!verify(g, witness(g))) throw Error(JSON.stringify({core, sizes}));
    checked++;
  }
}
console.log("Verified connected cases:", checked, "of", 8 * 4 ** 7, "parameter choices.");

