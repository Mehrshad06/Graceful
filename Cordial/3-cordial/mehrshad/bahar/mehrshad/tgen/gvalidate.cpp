// gvalidate.cpp -- compare the profile solver (Theorem G1) with the old independent
// exhaustive search  ..\..\..\ala_3_equitable_with_labelings.txt  (n<=8, t<n, m<=k<=8).
// For every YES the explicit labelling is rebuilt and checked on the real graph.
#include "gcore.h"
using namespace gc;
int main(int argc, char** argv) {
    string path = argc > 1 ? argv[1] : "../../../ala_3_equitable_with_labelings.txt";
    ifstream in(path); if (!in) { printf("cannot open %s\n", path.c_str()); return 1; }
    string line; map<string, Profile> cache;
    long long tot = 0, agree = 0, dis = 0, yes = 0, verOK = 0;
    while (getline(in, line)) {
        int m, n, k, t, cls; char buf[64];
        if (sscanf(line.c_str(), "m=%d, n=%d, k=%d, t=%d, G_class=%d: %40[^\n]", &m, &n, &k, &t, &cls, buf) != 6) continue;
        bool oldYes = string(buf).find("NOT") == string::npos;
        getline(in, line); // header
        Graph G; G.n = n; G.t = t; G.rows.assign(n, 0);
        for (int i = 0; i < n; i++) { getline(in, line); istringstream ss(line); for (int j = 0; j < n; j++) { int x; ss >> x; if (x) G.rows[i] |= 1u << j; } }
        string key = to_string(n) + "|" + graphStr(G);
        auto it = cache.find(key); if (it == cache.end()) it = cache.emplace(key, computeProfile(G)).first;
        Witness w; bool y = solveG(m, k, it->second, &w);
        tot++;
        if (y == oldYes) agree++; else { dis++; printf("DISAGREE m=%d n=%d k=%d t=%d cls=%d old=%d new=%d\n", m, n, k, t, cls, oldYes, y); }
        if (y) { yes++; Labeling L; if (buildLabeling(G, w, L) && verifyLabeling(G, m, k, L)) verOK++; else printf("VERIFY FAIL m=%d n=%d k=%d t=%d\n", m, n, k, t); }
    }
    printf("instances=%lld agree=%lld disagree=%lld yes=%lld labelings verified=%lld  (profiles computed: %zu)\n", tot, agree, dis, yes, verOK, cache.size());
}
