// gfrag -- builds the HTML fragments of the general-t report (report/frag_g/*.html) from the results
// in cls/ and zones/ and from the closed formulas (bad parity, asymptotic cones, tail thresholds).
// Run from tgen/.
#include "gcore.h"
#include <regex>
using namespace gc;
static string readAll(const string& p) { ifstream f(p, ios::binary); if (!f) return ""; stringstream s; s << f.rdbuf(); return s.str(); }
static string M(const string& s) { return "<span class=\"m\">" + s + "</span>"; }
static string fa(long long x) { static const char* d[] = {"۰","۱","۲","۳","۴","۵","۶","۷","۸","۹"}; string s = to_string(x), o; for (char c : s) o += (c >= '0' && c <= '9') ? d[c - '0'] : string(1, c); return o; }
// ---- rationals for the cones
struct Q { long long p, q; };
static Q mk(long long a, long long b) { if (b < 0) { a = -a; b = -b; } long long g = __gcd(llabs(a), b); if (g == 0) g = 1; return {a / g, b / g}; }
static bool lessQ(Q a, Q b) { return (__int128)a.p * b.q < (__int128)b.p * a.q; }
static bool interval(int n, int q, int r, Q& lo, Q& hi) {
    long long D = r - q, W = 2LL * n - q - r; if (W < 0) return false;
    lo = mk(0, 1); hi = mk(2LL * r - 3LL * q, r); if (hi.p <= 0) return false;
    long long c2 = W * (3LL * r - 4LL * q) - 3 * D * r, r2 = q * (W + 3 * D); if (c2 <= 0) return false; Q l2 = mk(r2, c2); if (lessQ(lo, l2)) lo = l2;
    long long c3 = (long long)r * (3 * D - W), r3 = W * (4LL * r - 3LL * q) - 3 * D * q;
    if (c3 > 0) { Q h3 = mk(r3, c3); if (lessQ(h3, hi)) hi = h3; } else if (c3 == 0) { if (r3 < 0) return false; } else if (r3 < 0) { Q l3 = mk(r3, c3); if (lessQ(lo, l3)) lo = l3; }
    return !lessQ(hi, lo);
}
static string qs(Q a) { return a.q == 1 ? to_string(a.p) : to_string(a.p) + "/" + to_string(a.q); }
static bool diagCone(int n, Q& L, Q& H) { bool any = false;
    for (int q = 1; q <= n; q++) for (int r = 1; r <= n; r++) { if (q == r || (q + r) % 2) continue; Q lo, hi;
        if (q < r) { if (!interval(n, q, r, lo, hi)) continue; } else { Q l2, h2; if (!interval(n, r, q, l2, h2)) continue; lo = mk(h2.q, h2.p); hi = mk(l2.q, l2.p); }
        if (!any) { L = lo; H = hi; any = true; } else { if (lessQ(lo, L)) L = lo; if (lessQ(H, hi)) H = hi; } }
    return any; }
static bool wedgeSlope(int n, int pb, Q& best) { bool any = false;
    for (int q = 1; q <= n; q++) for (int r = 1; r <= n; r++) { if (pb == 0 && r % 2 == 0) continue; if (pb == 1 && q % 2) continue; if (q == r) continue; Q lo, hi;
        if (q < r) { if (!interval(n, q, r, lo, hi)) continue; } else { Q l2, h2; if (!interval(n, r, q, l2, h2)) continue; hi = mk(l2.q, l2.p); }
        if (!any || lessQ(best, hi)) best = hi; any = true; }
    return any; }
// ---- tails
static int gn, gt;
static vector<long long> Kset(int s) { vector<long long> out; long long Nres = ((s + 2LL * gn) % 3 + 3) % 3, Eres = ((long long)gn * (s + gt) % 3 + 3) % 3;
    auto eps = [](long long r) { vector<int> v; if (r == 0) v = {0}; else if (r == 1) v = {-1, 2}; else v = {-2, 1}; return v; };
    for (int ev : eps(Nres)) for (int ee : eps(Eres)) { long long x = (long long)gn * (2 * gn - gt + ev) - ee; if (x % 3 == 0) out.push_back(x / 3); } return out; }
static long long Jf(long long K, int pi) { if (K == 0) return 0; if (K < 0) return LLONG_MAX; long long b = LLONG_MAX; for (int q = 1; q <= gn; q++) if (K % q == 0 && ((K / q) % 2 + 2) % 2 == pi) b = min(b, K / q); return b; }
// ---- translation of classification lines
static string tr(const string& line) {
    smatch mm; string s = line;
    auto rep = [&](const string& re, const string& out) { s = regex_replace(s, regex(re), out); };
    static regex rWhole(R"(whole class m=(\d), k=(\d) \(mod 6\): NOT 3-cordial.*)");
    static regex rClassLo(R"(class m=(\d), k=(\d) \(mod 6\) with m,k>=(\d+): NOT 3-cordial.*)");
    static regex rStripK(R"(m=(\d), k=(\d) \(mod 6\), m>=(\d+), k>=2m([+-]\d+) : NOT 3-cordial \(strip\)( \[irregular line\(s\) between\])? ; YES for k<=2m([+-]\d+))");
    static regex rStripM(R"(m=(\d), k=(\d) \(mod 6\), k>=(\d+), m>=2k([+-]\d+) : NOT 3-cordial \(strip\)( \[irregular line\(s\) between\])? ; YES for m<=2k([+-]\d+))");
    static regex rZoneK(R"(ZONE class m=(\d), k=(\d) \(mod 6\): YES for k<=2m([+-]\d+).*)");
    static regex rZoneM(R"(ZONE class m=(\d), k=(\d) \(mod 6\): YES for m<=2k([+-]\d+).*)");
    static regex rDiag(R"(whole class m=(\d), k=(\d) \(mod 6\): neither lifting cone applies -> DIAGONAL ZONE.*)");
    static regex rRow(R"((row m|column k)=(\d+): NO for (k|m) in \{([^}]*)\}(.*)\s+\[K\*=(\d+)\])");
    string t = line; while (!t.empty() && t[0] == ' ') t.erase(0, 1);
    if (regex_match(t, mm, rWhole)) return "<li>کلِ کلاسِ " + M("m ≡ " + string(mm[1]) + ", k ≡ " + string(mm[2]) + " (mod 6)") + ": <b>نیست</b>.</li>";
    if (regex_match(t, mm, rClassLo)) return "<li>کلاسِ " + M("m ≡ " + string(mm[1]) + ", k ≡ " + string(mm[2]) + " (mod 6)") + " با " + M("m, k ≥ " + string(mm[3])) + ": <b>نیست</b>.</li>";
    if (regex_match(t, mm, rStripK)) return "<li>" + M("m ≡ " + string(mm[1]) + ", k ≡ " + string(mm[2]) + " (mod 6)") + ": برای " + M("k ≤ 2m" + string(mm[6])) + " هست؛ برای " + M("m ≥ " + string(mm[3]) + ", k ≥ 2m" + string(mm[4])) + " <b>نیست</b>" + (mm[5].length() ? "؛ خط‌های بینِ این دو: جدولِ چندتایی‌های فعال (بخش ۷)" : "") + ".</li>";
    if (regex_match(t, mm, rStripM)) return "<li>" + M("m ≡ " + string(mm[1]) + ", k ≡ " + string(mm[2]) + " (mod 6)") + ": برای " + M("m ≤ 2k" + string(mm[6])) + " هست؛ برای " + M("k ≥ " + string(mm[3]) + ", m ≥ 2k" + string(mm[4])) + " <b>نیست</b>" + (mm[5].length() ? "؛ خط‌های بینِ این دو: جدولِ چندتایی‌های فعال (بخش ۷)" : "") + ".</li>";
    if (regex_match(t, mm, rZoneK)) return "<li>" + M("m ≡ " + string(mm[1]) + ", k ≡ " + string(mm[2]) + " (mod 6)") + ": برای " + M("k ≤ 2m" + string(mm[3])) + " هست؛ بالاتر از آن <b>ناحیه‌ی گُوِه‌ای</b> (جدولِ چندتایی‌های فعال، بخش ۷)؛ برای " + M("k ≥ K<sub>r</sub>(m)") + " نیست.</li>";
    if (regex_match(t, mm, rZoneM)) return "<li>" + M("m ≡ " + string(mm[1]) + ", k ≡ " + string(mm[2]) + " (mod 6)") + ": برای " + M("m ≤ 2k" + string(mm[3])) + " هست؛ بالاتر از آن <b>ناحیه‌ی گُوِه‌ای</b> (بخش ۷)؛ برای " + M("m ≥ K<sub>r</sub>(k)") + " نیست.</li>";
    if (regex_match(t, mm, rDiag)) return "<li>کلاسِ " + M("m ≡ " + string(mm[1]) + ", k ≡ " + string(mm[2]) + " (mod 6)") + ": <b>ناحیه‌ی قطری</b> (بخش ۷).</li>";
    if (regex_match(t, mm, rRow)) {
        bool row = string(mm[1]) == "row m"; string var = row ? "k" : "m", fix = row ? "m" : "k";
        string iso = mm[4]; string rest = mm[5]; string o = "<li>" + M(fix + " = " + string(mm[2])) + ": نیست برای " + M(var + " ∈ {" + iso + "}");
        static regex rt(R"(U \{(k|m)>=(\d+), =(\d) \(mod 3\)\})"); for (sregex_iterator it(rest.begin(), rest.end(), rt), e; it != e; ++it) o += " ∪ " + M("{" + var + " ≥ " + string((*it)[2]) + ", " + var + " ≡ " + string((*it)[3]) + " (mod 3)}");
        return o + "</li>"; }
    return "";
}
int main() {

    // ---------- F1: bad parity + asymptotic cones
    { ostringstream o;
      o << "<table class=\"t\"><tr><th>" << M("n") << "</th><th>" << M("t") << "</th><th>" << M("K<sub>1</sub>* = n(2n−t)/3") << "</th><th>نوع مانع</th><th>ناحیه‌ی قطری (هر دو طرف بد)</th><th>شیبِ لبه‌ی بالاییِ گُوِه " << M("ρ*") << "</th></tr>\n";
      for (int n = 3; n <= 16; n++) for (int t = 1; t <= n; t++) { int pb = badParity(n, t); if (pb < 0) continue; long long K1 = (long long)n * (2 * n - t) / 3;
          string diag; Q L, H; if (pb == 0) diag = "تهی (زوجیت، همه‌ی m, k)"; else if (!diagCone(n, L, H)) diag = "تهی"; else diag = M("[" + qs(L) + ", " + qs(H) + "]");
          Q b; string w = "—"; if (wedgeSlope(n, pb, b)) { char buf[64]; snprintf(buf, 64, "%s ≈ %.3f", qs(b).c_str(), (double)b.p / b.q); w = M(buf); }
          o << "<tr><td>" << n << "</td><td>" << t << "</td><td>" << K1 << "</td><td>" << (pb == 0 ? "زوجیت (" + M("K<sub>1</sub>*") + " فرد)" : "۲-ادیک") << "</td><td>" << diag << "</td><td>" << w << "</td></tr>\n"; }
      o << "</table>\n"; ofstream("../report/frag_g/badparity.html") << o.str(); }
    // ---------- F2: tail thresholds
    { ostringstream o; o << "<table class=\"t small\"><tr><th>" << M("n") << "</th><th>" << M("t") << "</th>";
      for (int s = 0; s < 3; s++) for (int pi = 0; pi < 2; pi++) o << "<th>" << M("T(" + to_string(s) + "," + to_string(pi) + ")") << "</th>"; o << "</tr>\n";
      for (gn = 2; gn <= 10; gn++) for (gt = 1; gt <= gn; gt++) { o << "<tr><td>" << gn << "</td><td>" << gt << "</td>";
          for (int s = 0; s < 3; s++) for (int pi = 0; pi < 2; pi++) { long long b = LLONG_MAX; for (long long K : Kset(s)) b = min(b, Jf(K, pi)); o << "<td>" << M(b == LLONG_MAX ? string("∞") : to_string(b - (gn - gt))) << "</td>"; }
          o << "</tr>\n"; }
      o << "</table>\n"; ofstream("../report/frag_g/tails.html") << o.str(); }
    // ---------- F3/F4: classifications n <= 8
    ostringstream sum; sum << "<table class=\"t\"><tr><th>" << M("n") << "</th><th>" << M("t") << "</th><th>تعداد هسته‌ها</th><th>دسته‌بندی‌های متمایز</th><th>کلاس‌های کاملِ «نیست»</th><th>نوارها/گُوِه‌ها</th><th>ناحیه‌ی قطری</th><th>سطرهای دارای «نیست»</th></tr>\n";
    for (int n = 2; n <= 8; n++) { ostringstream o;
        o << "<h3>" << M("n = " + to_string(n)) << "</h3>\n";
        for (int t = 1; t <= n; t++) {
            vector<string> bodies; vector<vector<int>> members; int cores = 0; string anyHeader;
            for (int g = 1;; g++) { string f = readAll("cls/cls_n" + to_string(n) + "_t" + to_string(t) + "_G" + to_string(g) + ".txt"); if (f.empty()) break; cores++;
                istringstream ss(f); string ln, body; while (getline(ss, ln)) { if (!ln.empty() && ln.back() == 13) ln.pop_back(); if (ln.rfind("CLASSIFICATION", 0) == 0 || ln.rfind("|Pi", 0) == 0 || ln.rfind("witnesses", 0) == 0 || ln.rfind("q-side", 0) == 0 || ln.rfind("(rows/columns", 0) == 0) continue; body += ln + "\n"; }
                int idx = -1; for (size_t i = 0; i < bodies.size(); i++) if (bodies[i] == body) idx = i; if (idx < 0) { bodies.push_back(body); members.push_back({}); idx = bodies.size() - 1; } members[idx].push_back(g); }
            if (!cores) continue;
            // summary counts from the first body
            int whole = 0, strips = 0, diag = 0, rowsNo = 0; { istringstream ss(bodies[0]); string ln; while (getline(ss, ln)) {
                if (ln.find("whole class") != string::npos && ln.find("NOT") != string::npos) whole++; else if (ln.find("with m,k>=") != string::npos) whole++;
                else if (ln.find("DIAGONAL") != string::npos) diag++; else if (ln.find("strip") != string::npos || ln.find("ZONE class") != string::npos) strips++;
                else if (ln.find("row m=") != string::npos) rowsNo++; } }
            sum << "<tr><td>" << n << "</td><td>" << t << "</td><td>" << cores << "</td><td>" << bodies.size() << "</td><td>" << whole << "</td><td>" << strips << "</td><td>" << diag << "</td><td>" << rowsNo << "</td></tr>\n";
            if (n == 8) continue;   // details only for n <= 7
            for (size_t i = 0; i < bodies.size(); i++) {
                o << "<div class=\"cls\"><b>" << M("n = " + to_string(n) + ", t = " + to_string(t)) << "</b> — هسته‌های ";
                for (size_t j = 0; j < members[i].size(); j++) o << (j ? "، " : "") << M("G" + to_string(members[i][j]));
                o << "<ul>"; istringstream ss(bodies[i]); string ln; bool anyLine = false; string box;
                vector<string> rowsL, colsL; { istringstream s2(bodies[i]); string l2; while (getline(s2, l2)) { if (l2.find("row m=") != string::npos) rowsL.push_back(regex_replace(regex_replace(l2.substr(l2.find("=")), regex("[(]mod"), "(MOD"), regex("k"), "#")); else if (l2.find("column k=") != string::npos) colsL.push_back(regex_replace(regex_replace(l2.substr(l2.find("=")), regex("[(]mod"), "(MOD"), regex("m"), "#")); } }
                bool mirror = rowsL == colsL;
                while (getline(ss, ln)) { if (mirror && ln.find("column k=") != string::npos) continue; if (ln.find("box [") != string::npos) { box = ln; continue; } string h = tr(ln); if (!h.empty()) { o << h << '\n'; anyLine = true; } }
                smatch mm; if (regex_search(box, mm, regex(R"(sporadic NO: (.*))"))) { string sp = mm[1]; o << "<li>نقاطِ پراکنده (خارج از موارد بالا): " << (sp.find("none") != string::npos ? string("هیچ") : M(sp)) << "</li>"; }
                if (!anyLine) o << "<li>هیچ خانواده‌ی «نیست»ی وجود ندارد.</li>";
                if (mirror) o << "<li>ستون‌ها (" << M("k") << " ثابت): قرینه‌ی سطرها.</li>";
                o << "<li>بقیه‌ی همه‌ی " << M("(m, k)") << "ها ۳-کوردیال‌اند.</li></ul></div>\n"; }
        }
        ofstream("../report/frag_g/cls_n" + to_string(n) + ".html") << o.str(); }
    sum << "</table>\n"; ofstream("../report/frag_g/cls_summary.html") << sum.str();
    printf("fragments written\n");
}
