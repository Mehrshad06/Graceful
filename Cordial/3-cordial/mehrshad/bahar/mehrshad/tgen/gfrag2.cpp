// gfrag2 -- report fragments: zones.html (zone tables), gdep.html (core dependence), examples.html.
// Run from tgen/ after zones_all.sh and gdep2 runs.
#include "gcore.h"
#include <regex>
using namespace gc;
static string readAll(const string& p) { ifstream f(p, ios::binary); if (!f) return ""; stringstream s; s << f.rdbuf(); string x = s.str(); x.erase(remove(x.begin(), x.end(), '\r'), x.end()); return x; }
static string M(const string& s) { return "<span class=\"m\">" + s + "</span>"; }
static vector<string> lines(const string& s) { vector<string> v; istringstream ss(s); string l; while (getline(ss, l)) v.push_back(l); return v; }
static string activeTable(const string& file, int maxRows) {
    auto L = lines(readAll(file)); ostringstream o; int cnt = 0;
    o << "<table class=\"t small\"><tr><th>" << M("q") << "</th><th>" << M("b") << "</th><th>" << M("r") << "</th><th>" << M("c") << "</th><th>" << M("μ") << "</th><th>" << M("X") << "</th></tr>";
    for (auto& l : L) { if (l.empty() || l[0] == '#') continue; if (++cnt > maxRows) continue; istringstream ss(l); int v[6]; for (int& x : v) ss >> x; o << "<tr>"; for (int x : v) o << "<td>" << M(to_string(x)) << "</td>"; o << "</tr>"; }
    o << "</table>"; if (cnt > maxRows) o << "<p class=\"small\">(" << cnt << " عضو؛ " << maxRows << " تای اول نشان داده شده‌اند؛ فهرستِ کامل در <code>" << file << "</code>.)</p>";
    return o.str(); }
static string zoneMap(int n, int t, int g, int al, int ka, char mode, int c, int win) {
    // the map is produced beforehand by:  gzone.exe n t g al ka mode c win > zones/map_n{n}_t{t}_G{g}_{al}_{ka}.txt
    (void)mode; (void)c; (void)win;
    auto L = lines(readAll("zones/map_n" + to_string(n) + "_t" + to_string(t) + "_G" + to_string(g) + "_" + to_string(al) + "_" + to_string(ka) + ".txt")); string o = "<pre style=\"direction:ltr;font-size:7.5pt;line-height:1.05;text-align:left\">"; bool on = false;
    for (auto& l : L) { if (l.rfind("map", 0) == 0) { on = true; o += l + "\n"; continue; } if (on) o += l + "\n"; }
    return o + "</pre>"; }
int main() {
    // ---------------- zones.html
    { ostringstream o;
      // (6,4)
      o << "<h3>" << M("n = 6, t = 4") << " (۲-ادیک، ۴ هسته) — سه کلاسِ قطری</h3>\n<table class=\"t\"><tr><th>کلاس " << M("(m, k) mod 6") << "</th><th>نوع</th><th>" << M("m<sub>0</sub>") << "</th><th>تعداد عضوهای فعال</th><th>" << M("(q, r)") << "</th></tr>";
      for (auto& l : lines(readAll("zones/cls_n6_t4_G1_summary.txt"))) { smatch mm; if (regex_search(l, mm, regex(R"(class \((\d),(\d)\) mode (\w) c=(-?\d+) : m0=(\d+) ; active elements: (\d+) ; by \(q,r\):(.*) ; window)")))
          o << "<tr><td>" << M("(" + string(mm[1]) + ", " + string(mm[2]) + ")") << "</td><td>" << (mm[3] == "D" ? "قطری" : "گُوِه") << "</td><td>" << mm[5] << "</td><td>" << mm[6] << "</td><td>" << M(mm[7]) << "</td></tr>"; }
      o << "</table><p>عضوهای فعال برای هر چهار هسته <b>یکسان</b>اند (پس ناحیه هم مستقل از هسته است). عضوهای فعالِ کلاسِ " << M("(1, 5)") << ": برای " << M("m, k ≥ 50") << " در این کلاس، گراف ۳-کوردیال است اگر و تنها اگر یکی از این ۱۶ شش‌تایی در قضیه‌ی G2 جوابِ صحیح بدهد.</p>";
      o << activeTable("zones/cls_n6_t4_G1_1_5_D.txt", 16);
      o << "<p>نقشه‌ی بخشی از ناحیه‌ی کلاسِ " << M("(1, 5)") << " (سطرها " << M("m") << "، ستون‌ها " << M("k") << " با گامِ ۶؛ <code>.</code> = هست، <code>#</code> = نیست):</p>" << zoneMap(6, 4, 1, 1, 5, 'D', 0, 60);
      // (7,5)
      o << "<h3>" << M("n = 7, t = 5") << " (زوجیت، ۴ هسته) — خط‌های بینابینیِ نوارها</h3><p>برای هر چهار هسته " << M("m<sub>0</sub> = 63") << " و عضوهای فعال یکسان‌اند:</p><table class=\"t\"><tr><th>کلاس</th><th>نوع</th><th>" << M("m<sub>0</sub>") << "</th><th>تعداد</th><th>" << M("(q, r)") << "</th></tr>";
      for (auto& l : lines(readAll("zones/cls_n7_t5_G1_summary.txt"))) { smatch mm; if (regex_search(l, mm, regex(R"(class \((\d),(\d)\) mode (\w) c=(-?\d+) : m0=(\d+) ; active elements: (\d+) ; by \(q,r\):(.*) ; window)")))
          o << "<tr><td>" << M("(" + string(mm[1]) + ", " + string(mm[2]) + ")") << "</td><td>" << (mm[3] == "W" ? M("k ≥ 2m" + string(mm[4])) : M("m ≥ 2k" + string(mm[4]))) << "</td><td>" << mm[5] << "</td><td>" << mm[6] << "</td><td>" << M(mm[7]) << "</td></tr>"; }
      o << "</table><p>عضوهای فعالِ کلاسِ " << M("(0, 1)") << ":</p>" << activeTable("zones/cls_n7_t5_G1_0_1_W.txt", 10);
      // (8,4)
      o << "<h3>" << M("n = 8, t = 4") << " (۲-ادیک، ۱۹۴ هسته)</h3><p>برای همه‌ی ۱۹۴ هسته ناحیه‌ها با قضیه‌ی G16 حل شدند (هیچ ناسازگاری‌ای در پنجره‌های آزمون نبود). آستانه‌ها برای همه‌ی هسته‌ها یکسان‌اند:</p><table class=\"t\"><tr><th>کلاس</th><th>نوع</th><th>" << M("m<sub>0</sub>") << "</th><th>تعداد عضوهای فعال (کمینه–بیشینه روی هسته‌ها)</th></tr>";
      map<string, pair<int,int>> rng; map<string, string> info;
      for (int g = 1; g <= 194; g++) for (auto& l : lines(readAll("zones/cls_n8_t4_G" + to_string(g) + "_summary.txt"))) { smatch mm; if (regex_search(l, mm, regex(R"(class \((\d),(\d)\) mode (\w) c=(-?\d+) : m0=(\d+) ; active elements: (\d+))"))) {
          string key = string(mm[1]) + "," + string(mm[2]); int a = stoi(mm[6]); if (!rng.count(key)) rng[key] = {a, a}; else { rng[key].first = min(rng[key].first, a); rng[key].second = max(rng[key].second, a); }
          info[key] = (mm[3] == "D" ? string("قطری") : (mm[3] == "W" ? M("k ≥ 2m" + string(mm[4])) : M("m ≥ 2k" + string(mm[4])))) + "</td><td>" + string(mm[5]); } }
      for (auto& [k, v] : rng) o << "<tr><td>" << M("(" + k + ")") << "</td><td>" << info[k] << "</td><td>" << v.first << "–" << v.second << "</td></tr>";
      o << "</table><p>برخلافِ " << M("n = 6") << "، اینجا مجموعه‌ی عضوهای فعال به هسته بستگی دارد و — طبق قضیه‌ی G19(ب) — پاسخ هم داخلِ ناحیه‌ها در نقاطی به هسته بستگی دارد. نمونه: عضوهای فعالِ گُوِه‌ی کلاسِ " << M("(1, 4)") << " برای هسته‌ی G1:</p>" << activeTable("zones/cls_n8_t4_G1_1_4_W.txt", 12);
      ofstream("../report/frag_g/zones.html") << o.str(); }
    // ---------------- gdep.html
    { ostringstream o; o << "<table class=\"t small\"><tr><th>" << M("(n, t)") << "</th><th>تعداد هسته</th><th>نقاطِ وابسته به هسته (و هسته‌های استثنا)</th></tr>";
      int nts[][2] = {{4,2},{5,2},{5,3},{6,2},{6,3},{6,4},{7,2},{7,3},{7,4},{7,5},{8,2},{8,3},{8,5},{8,6}};
      for (auto& nt : nts) { string f = readAll("results/gdep_n" + to_string(nt[0]) + "_t" + to_string(nt[1]) + ".txt"); auto L = lines(f);
          int C = 0; smatch mm; if (regex_search(f, mm, regex(R"((\d+) cores)"))) C = stoi(mm[1]);
          string pts; for (auto& l : L) { smatch m2; if (regex_search(l, m2, regex(R"(\((\d+),(\d+)\): (YES|NO) only for (.*)\((\d+) of)"))) { string who = m2[4]; while (!who.empty() && who.back() == ' ') who.pop_back();
                  pts += M("(" + string(m2[1]) + ", " + string(m2[2]) + ")") + ": " + (m2[3] == "YES" ? "فقط برای " + M(who) + " هست" : "فقط برای " + M(who) + " نیست") + "؛ "; } }
          if (pts.empty()) pts = "هیچ (پاسخ برای همه‌ی هسته‌ها یکسان است)";
          o << "<tr><td>" << M("(" + to_string(nt[0]) + ", " + to_string(nt[1]) + ")") << "</td><td>" << C << "</td><td style=\"text-align:right\">" << pts << "</td></tr>"; }
      o << "</table><p>(<span class=\"m\">(n, t)</span>هایی که فقط یک هسته دارند یا در جدول نیستند هیچ وابستگی‌ای ندارند. شماره‌ی هسته‌ها همان ترتیبِ فایل‌های <code>tgen/graphs/</code> است. هسته‌های استثنا: برای <span class=\"m\">(4,2)</span> G1 = <span class=\"m\">2C<sub>4</sub></span> (در برابرِ G2 = <span class=\"m\">C<sub>8</sub></span>)، برای <span class=\"m\">(6,3)</span> G1 = <span class=\"m\">2K<sub>3,3</sub></span>، برای <span class=\"m\">(7,4)</span> G16 = متممِ گرافِ هیوود (گرافِ وقوعِ صفحه‌ی فانو)، برای <span class=\"m\">(8,2)</span> G1 = <span class=\"m\">4C<sub>4</sub></span>.)</p>";
      string f = readAll("results/gdep_n8_t4.txt"); auto L = lines(f); string pts; int shown = 0, total = 0;
      for (auto& l : L) { smatch m2; if (regex_search(l, m2, regex(R"(\((\d+),(\d+)\): (YES|NO) only for (.*)\((\d+) of)"))) { total++; if (shown < 24) { shown++; pts += M("(" + string(m2[1]) + ", " + string(m2[2]) + ")") + " "; } } }
      o << "<p><b>" << M("(n, t) = (8, 4)") << ":</b> " << total << " نقطه در " << M("[1,160]<sup>2</sup>") << "؛ اولین‌ها: " << pts << "… (فهرست کامل با هسته‌ها: <code>tgen/results/gdep_n8_t4.txt</code>).</p>";
      ofstream("../report/frag_g/gdep.html") << o.str(); }
    // ---------------- examples.html
    { ostringstream o; o << "<p>چند برچسب‌گذاریِ صریح (برای هسته‌های غیرِ تطابق). هر سطرِ هسته فهرستِ همسایه‌های " << M("b<sub>i</sub>") << " در " << M("c<sub>1</sub>…c<sub>n</sub>") << " است. همه روی گراف بررسی شده‌اند.</p><table class=\"t lab\"><tr><th>" << M("(n, t)") << "، هسته</th><th>" << M("(m, k)") << "</th><th>A</th><th>B</th><th>C</th><th>D</th><th>رأس‌ها / یال‌ها</th></tr>";
      struct Ex { int n, t, g, m, k; } ex[] = {{3,2,1,5,7},{3,3,1,4,5},{4,2,2,5,7},{5,2,2,6,9},{6,4,1,55,53},{7,4,16,3,5},{7,5,1,4,10},{8,4,1,3,4},{8,4,190,5,6}};
      for (auto& e : ex) { auto Gs = enumerateCached(e.n, e.t); Graph G = Gs[e.g - 1]; auto P = computeProfile(G); Witness w; Labeling L; array<long long,3> V, E;
          if (!solveG(e.m, e.k, P, &w) || !buildLabeling(G, w, L) || !verifyLabeling(G, e.m, e.k, L, &V, &E)) { o << "<tr><td colspan=7>FAIL " << e.n << "," << e.t << "</td></tr>"; continue; }
          auto str = [](const vector<int>& v) { string s; for (int x : v) s += char('0' + x); return s; };
          o << "<tr><td class=\"mono\">(" << e.n << "," << e.t << ") G" << e.g << "<br>" << graphStr(G) << "</td><td>" << M("(" + to_string(e.m) + ", " + to_string(e.k) + ")") << "</td><td class=\"mono\">" << str(L.A) << "</td><td class=\"mono\">" << str(L.B) << "</td><td class=\"mono\">" << str(L.C) << "</td><td class=\"mono\">" << str(L.D) << "</td><td class=\"mono\">V=(" << V[0] << "," << V[1] << "," << V[2] << ")<br>E=(" << E[0] << "," << E[1] << "," << E[2] << ")</td></tr>"; }
      o << "</table><p>فهرست‌های کامل: <code>tgen/results/labelings_general_n2-7_mk12.txt</code> (همه‌ی هسته‌ها، " << M("n ≤ 7") << "، " << M("m, k ≤ 12") << ") و <code>labelings_general_n8_mk8.txt</code> (همه‌ی ۳۱۳ هسته‌ی " << M("n = 8") << "، " << M("m, k ≤ 8") << ").</p>";
      ofstream("../report/frag_g/examples.html") << o.str(); }
    printf("fragments2 written\n");
}
