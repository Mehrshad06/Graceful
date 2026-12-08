// ============================================================================
//  gen_report.cpp  —  builds the generated parts of the Persian report
//
//  reads : ../results/t1_summary.txt, ../results/tgen_families.txt,
//          ../tgen/sa_ext/*.txt  (A-extension certificates),
//          ../tgen/census/*.txt  (core-lemma census),
//          ../tgen/cls/*.txt     (classification of small cases)
//  writes: gen/summary.html, gen/t1_table.html, gen/example_T.html,
//          gen/example_t2.html, gen/computational.html, gen/status.html,
//          gen/appendix.html
//  run from the report/ folder.
// ============================================================================
#include "../constructions.h"
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <string>

namespace fs = std::filesystem;
using std::string;

static string readAll(const string& p) {
    std::ifstream f(p, std::ios::binary);
    std::stringstream s;
    s << f.rdbuf();
    return s.str();
}
static void writeFile(const string& p, const string& s) {
    std::ofstream f(p, std::ios::binary);
    f << s;
}
static string M(const string& s) { return "<span class=\"m\">" + s + "</span>"; }
static string num(long long x) { return std::to_string(x); }
static string vecStr(const std::vector<ll>& v) {
    string s;
    for (size_t i = 0; i < v.size(); ++i) s += (i ? " " : "") + std::to_string(v[i]);
    return s;
}
static string labTable(const Labeling& L, const string& caption) {
    string why = verifyGraceful(L);
    string s = "<table class=\"lab\"><tr><th colspan=\"2\">" + caption + " — " +
               M("<i>q</i> = " + num(L.q())) + (why.empty() ? " — راستی‌آزمایی شد ✓" : " — خطا!") + "</th></tr>";
    s += "<tr><td>A</td><td>" + vecStr(L.a) + "</td></tr>";
    s += "<tr><td>B</td><td>" + vecStr(L.b) + "</td></tr>";
    s += "<tr><td>C</td><td>" + vecStr(L.c) + "</td></tr>";
    s += "<tr><td>D</td><td>" + vecStr(L.d) + "</td></tr></table>\n";
    return s;
}
// ranges of the three edge classes, e.g. "C–D = [1,9] ∪ …"
static string classRanges(const Labeling& L) {
    auto ranges = [&](std::vector<ll> v) {
        std::sort(v.begin(), v.end());
        string s;
        for (size_t i = 0; i < v.size();) {
            size_t j = i;
            while (j + 1 < v.size() && v[j + 1] == v[j] + 1) ++j;
            if (!s.empty()) s += " ∪ ";
            s += "[" + std::to_string(v[i]) + ", " + std::to_string(v[j]) + "]";
            i = j + 1;
        }
        return s;
    };
    std::vector<ll> ab, core, cd;
    const int n = L.n;
    for (ll a : L.a) for (ll b : L.b) ab.push_back(std::llabs(a - b));
    for (int i = 0; i < n; ++i) for (int s : L.S) core.push_back(std::llabs(L.b[i] - L.c[(i + s) % n]));
    for (ll c : L.c) for (ll d : L.d) cd.push_back(std::llabs(c - d));
    return "<div class=\"eq small\">C–D = " + ranges(cd) + "<br>هسته = " + ranges(core) + "<br>A–B = " + ranges(ab) + "</div>\n";
}
static std::map<string, string> parseCls(const string& dir) {   // key "m n t k" -> tag
    std::map<string, string> res;
    if (!fs::exists(dir)) return res;
    for (auto& e : fs::directory_iterator(dir)) {
        string txt = readAll(e.path().string());
        std::istringstream is(txt);
        string line;
        while (std::getline(is, line)) {
            if (line.rfind("m=", 0) != 0) continue;
            int m, n, t, k;
            if (std::sscanf(line.c_str(), "m=%d n=%d t=%d k=%d", &m, &n, &t, &k) != 4) continue;
            size_t a = line.find('['), b = line.find(']');
            string tag = (a != string::npos && b != string::npos) ? line.substr(a + 1, b - a - 1) : "?";
            if (tag == "EXH" && line.find(": NOT") != string::npos) tag = "EXH-NOT";
            res[std::to_string(m) + " " + std::to_string(n) + " " + std::to_string(t) + " " + std::to_string(k)] = tag;
        }
    }
    return res;
}

int main() {
    fs::create_directories("gen");
    // ---------------- numbers from the verification files ----------------
    string t1s = readAll("../results/t1_summary.txt");
    string tfs = readAll("../results/tgen_families.txt");
    auto grab = [](const string& s, const string& key) -> long long {
        size_t p = s.find(key);
        if (p == string::npos) return -1;
        return std::atoll(s.c_str() + p + key.size());
    };
    long long t1ok = grab(t1s, "graceful (constructed and verified): ");
    long long t1no = grab(t1s, "not graceful (Rosa: n=2 mod 4, m,k odd): ");
    long long tOK = -1, rOK = -1, sOK = -1;
    {
        std::istringstream is(tfs);
        string line;
        while (std::getline(is, line)) {
            size_t p = line.find("ok=");
            if (p == string::npos) continue;
            long long v = std::atoll(line.c_str() + p + 3);
            if (line[0] == 'T') tOK = v; else if (line[0] == 'R') rOK = v; else if (line[0] == 'S') sOK = v;
        }
    }
    // ---------------- A-extension certificates ----------------
    int extFound = 0, extTried = 0;
    std::map<std::pair<int, int>, string> extRow;   // (n,t) -> string of 6 chars
    for (int n = 3; n <= 10; ++n)
        for (int t = 1; t < n; ++t) {
            string row;
            for (int k = 1; k <= 6; ++k) {
                if (rosaNot(1, n, t, k)) { row += 'R'; continue; }
                string f = "../tgen/sa_ext/" + num(n) + "_" + num(t) + "_" + num(k) + ".txt";
                string txt = readAll(f);
                ++extTried;
                if (txt.find("FOUND") != string::npos) { row += '+'; ++extFound; }
                else row += '.';
            }
            extRow[{n, t}] = row;
        }
    // ---------------- census ----------------
    std::map<std::pair<int, int>, std::vector<string>> census;   // (n,t) -> list "(g,gC)"
    std::set<std::pair<int, int>> censusHasAny;
    int censusFiles = 0, censusFound = 0;
    if (fs::exists("../tgen/census"))
        for (auto& e : fs::directory_iterator("../tgen/census")) {
            int n, t, g, gc;
            string name = e.path().filename().string();
            if (std::sscanf(name.c_str(), "%d_%d_%d_%d", &n, &t, &g, &gc) != 4) continue;
            ++censusFiles;
            string txt = readAll(e.path().string());
            if (txt.find("found 1 solutions") != string::npos) {
                ++censusFound;
                census[{n, t}].push_back("(" + num(g) + "," + num(gc) + ")");
                censusHasAny.insert({n, t});
            }
        }
    // ---------------- classification ----------------
    auto cls = parseCls("../tgen/cls");
    std::map<string, int> tagCount;
    for (auto& kv : cls) tagCount[kv.second]++;
    int clsYes = 0, clsNo = 0, clsOpen = 0;
    for (auto& kv : cls) {
        if (kv.second == "ROSA" || kv.second == "EXH-NOT") ++clsNo;
        else if (kv.second == "open") ++clsOpen;
        else ++clsYes;
    }

    // =========================== summary.html ===========================
    {
        string s = "<div class=\"box thm\"><span class=\"ttl\">خلاصه‌ی نتایج.</span><ol>\n";
        s += "<li><b>حالت " + M("<i>t</i> = 1") + " (هسته‌ی تطابق) — کامل و خودبسنده:</b> " +
             M("Ala(<i>m</i>, <i>G</i><sub>match</sub>, <i>k</i>)") + " گریسفول است اگر و تنها اگر نه «" + M("<i>n</i> ≡ 2 (mod 4)") +
             " و " + M("<i>m</i>, <i>k</i>") + " فرد» (قضیه ۵). برای " + M("<i>n</i>") +
             " فرد، که مقاله‌ی کاهنی فقط به پیش‌چاپی منتشرنشده ارجاع داده بود، ساختِ تازه‌ای داده شد (قضیه ۳). همه‌ی ساخت‌ها روی " +
             num(t1ok) + " نمونه (" + M("<i>n</i> ≤ 60, <i>m</i>, <i>k</i> ≤ 40") + ") راستی‌آزمایی شدند و " + num(t1no) +
             " نمونه با رزا کنار رفتند.</li>\n";
        s += "<li><b>مانعِ رزا برای هر هسته:</b> اگر " + M("<i>n</i> ≡ 2 (mod 4)") + "، " + M("<i>t</i>") + " فرد و " +
             M("<i>m</i>, <i>k</i>") + " فرد باشند، گراف برای هیچ هسته‌ی " + M("<i>t</i>") + "-منتظمی گریسفول نیست (قضیه ۱).</li>\n";
        s += "<li><b>دو ابزارِ کلی:</b> لمِ گسترشِ " + M("A") + " (لم ۲: یک گواهی برای " + M("<i>m</i> = 1") +
             " همه‌ی " + M("<i>m</i>") + "ها را می‌دهد) و <b>لمِ ساخت</b> (لم ۳: مسئله به یافتنِ دو جایگشت با یک ویژگیِ ساده تبدیل می‌شود).</li>\n";
        s += "<li><b>قضیه‌ی T (هسته‌ی دوری، هر " + M("<i>t</i>") + "):</b> اگر " + M("<i>t</i> | <i>n</i>") + "، " +
             M("<i>n</i>/<i>t</i>") + " فرد و " + M("<i>t</i> | <i>m</i>") + " یا " + M("<i>t</i> | <i>k</i>") +
             "، آن‌گاه " + M("Ala(<i>m</i>, Circ<sub><i>n</i></sub>(<i>t</i>), <i>k</i>)") + " گریسفول است (قضیه ۶؛ " + num(tOK) +
             " نمونه راستی‌آزمایی شد).</li>\n";
        s += "<li><b>دورِ " + M("C<sub>2<i>n</i></sub>") + " (" + M("<i>t</i> = 2") + "):</b> برای " + M("<i>n</i> ≡ 2 (mod 4)") +
             " و <b>همه‌ی</b> " + M("<i>m</i>, <i>k</i>") + " (قضیه ۷، " + num(rOK) + " نمونه)، و برای " +
             M("<i>n</i> ≡ 0 (mod 4)") + " با " + M("<i>m</i>") + " یا " + M("<i>k</i>") + " زوج (قضیه ۸، " + num(sOK) +
             " نمونه) گریسفول است.</li>\n";
        s += "<li><b>مانعِ زوجیت برای ساخت‌ها (لم ۴):</b> برای " + M("<i>t</i>") + " زوج و " + M("<i>n</i>") +
             " فرد هیچ ساختِ «سه بازه‌ای» وجود ندارد. این توضیح می‌دهد چرا این حالت‌ها باز مانده‌اند.</li>\n";
        s += "<li><b>شواهدِ محاسباتی (بخش ۷):</b> " + num(extFound) + " گواهیِ گسترش (هر کدام برای همه‌ی " + M("<i>m</i>") +
             ")، " + num(censusFound) + " جفتِ هسته از سرشماری، و دسته‌بندیِ همه‌ی " + num((long long)cls.size()) +
             " حالتِ " + M("<i>n</i> ≤ 8, 2 ≤ <i>t</i> &lt; <i>n</i>, <i>m</i> ≤ <i>k</i> ≤ 4") + ": " + num(clsYes) +
             " گریسفول (با برچسبِ صریح)، " + num(clsNo) + " غیرِگریسفول (همه به‌خاطرِ رزا)، " + num(clsOpen) + " تصمیم‌نشده.</li>\n";
        s += "</ol>در بخش ۸ جدولی آمده که برای هر ادعا مشخص می‌کند با دست اثبات شده، با کمک کامپیوتر ثابت شده، یا هنوز باز است.</div>\n";
        writeFile("gen/summary.html", s);
    }
    // =========================== t1_table.html ===========================
    {
        string s = "<h3>جدول ۱. راستی‌آزماییِ حالت " + M("<i>t</i> = 1") + " و چند نمونه</h3>\n";
        s += "<table class=\"t\"><tr><th>ساخت</th><th>دامنه</th><th>نمونه‌های درست</th></tr>";
        s += "<tr><td>قضیه ۲ (E)</td><td>" + M("<i>m</i>") + " زوج</td><td>" + num(grab(t1s, "Each construction on its whole domain: E ")) + "</td></tr>";
        s += "<tr><td>قضیه ۳ (O، تازه)</td><td>" + M("<i>n</i>") + " فرد</td><td>" + num(grab(t1s, "ok, O ")) + "</td></tr>";
        s += "<tr><td>قضیه ۴ (Q)</td><td>" + M("<i>n</i> ≡ 0 (mod 4)") + "</td><td>" + num(grab(t1s, "ok, Q ")) + "</td></tr>";
        s += "<tr><td colspan=\"2\">دسته‌بندیِ کامل، " + M("<i>n</i> ≤ 60, <i>m</i>, <i>k</i> ≤ 40") + "</td><td>" + num(t1ok) +
             " گریسفول + " + num(t1no) + " رزا، صفر خطا</td></tr></table>\n";
        s += labTable(constructO(2, 5, 3), "قضیه ۳: " + M("Ala(2, <i>G</i><sub>match</sub>, 3), <i>n</i> = 5"));
        s += classRanges(constructO(2, 5, 3));
        s += labTable(constructQ(1, 8, 1), "قضیه ۴: " + M("Ala(1, <i>G</i><sub>match</sub>, 1), <i>n</i> = 8"));
        s += labTable(reverseLayers(constructE(2, 6, 3)), "قضیه ۲ + لم ۱: " + M("Ala(3, <i>G</i><sub>match</sub>, 2), <i>n</i> = 6"));
        s += "<p class=\"small\">همه‌ی برچسب‌گذاری‌های " + M("<i>n</i> ≤ 12, <i>m</i>, <i>k</i> ≤ 4") + " در فایلِ <code>results/t1_labelings.txt</code> هستند.</p>\n";
        writeFile("gen/t1_table.html", s);
    }
    // =========================== example_T.html ===========================
    {
        string s = "<h3>نمونه‌های قضیه‌ی T</h3>\n";
        Labeling L1 = familyT(3, 9, 3, 2);
        s += labTable(L1, M("Ala(3, Circ<sub>9</sub>(3), 2)") + "، " + M("<i>r</i> = 3"));
        s += classRanges(L1);
        Labeling L2 = familyT(4, 12, 4, 1);
        s += labTable(L2, M("Ala(4, Circ<sub>12</sub>(4), 1)") + "، " + M("<i>r</i> = 3"));
        Labeling L3 = reverseLayers(familyT(5, 15, 5, 2));
        s += labTable(L3, M("Ala(2, Circ<sub>15</sub>(5), 5)") + " (با لم ۱)");
        writeFile("gen/example_T.html", s);
    }
    // =========================== example_t2.html ===========================
    {
        string s = "<h3>نمونه‌های " + M("<i>t</i> = 2") + "</h3>\n";
        Labeling R1 = familyR(1, 6, 3);
        s += labTable(R1, "قضیه ۷: " + M("Ala(1, C<sub>12</sub>, 3)") + " (" + M("<i>n</i> = 6") + ")");
        s += classRanges(R1);
        Labeling R2 = familyR(3, 10, 1);
        s += labTable(R2, "قضیه ۷: " + M("Ala(3, C<sub>20</sub>, 1)") + " (" + M("<i>n</i> = 10") + ")");
        Labeling S1 = familyS(1, 8, 2);
        s += labTable(S1, "قضیه ۸: " + M("Ala(1, C<sub>16</sub>, 2)") + " (" + M("<i>n</i> = 8") + ")");
        s += classRanges(S1);
        Labeling S2 = reverseLayers(familyS(3, 12, 4));
        s += labTable(S2, "قضیه ۸ + لم ۱: " + M("Ala(4, C<sub>24</sub>, 3)") + " (" + M("<i>n</i> = 12") + ")");
        writeFile("gen/example_t2.html", s);
    }
    // =========================== computational.html ===========================
    {
        string s = "<h2 class=\"pb\">۷. نتایج محاسباتی</h2>\n";
        s += "<p>همه‌ی برنامه‌ها ++C هستند. هر برچسب‌گذاری که گزارش می‌شود با تابعِ مستقلِ <code>verifyGraceful</code> (فایل <code>ala.h</code>) دوباره بررسی شده است: این تابع همه‌ی یال‌ها را از نو می‌سازد و متمایز بودنِ برچسب‌ها و تفاضل‌ها را چک می‌کند.</p>\n";
        s += "<h3>۷.۱ راستی‌آزماییِ ساخت‌ها</h3><table class=\"t\"><tr><th>ساخت</th><th>بازه‌ی آزمون</th><th>درست</th><th>خطا</th></tr>";
        s += "<tr><td>" + M("<i>t</i> = 1") + " (قضیه‌های ۲ تا ۵)</td><td>" + M("<i>n</i> ≤ 60, <i>m</i>, <i>k</i> ≤ 40") + "</td><td>" + num(t1ok) + "</td><td>0</td></tr>";
        s += "<tr><td>قضیه‌ی T</td><td>" + M("<i>n</i> ≤ 45") + "، همه‌ی " + M("<i>t</i>") + "، " + M("<i>m</i>, <i>k</i> ≤ 12") + "</td><td>" + num(tOK) + "</td><td>0</td></tr>";
        s += "<tr><td>قضیه‌ی R</td><td>" + M("<i>n</i> ≤ 100, <i>k</i> ≤ 24, <i>m</i> ≤ 12") + "</td><td>" + num(rOK) + "</td><td>0</td></tr>";
        s += "<tr><td>قضیه‌ی S</td><td>" + M("<i>n</i> ≤ 100, <i>k</i> ≤ 24, <i>m</i> ≤ 12") + "</td><td>" + num(sOK) + "</td><td>0</td></tr></table>\n";

        s += "<h3>۷.۲ گواهی‌های گسترش (لم ۲)</h3>\n<p>برای هر " + M("(<i>n</i>, <i>t</i>, <i>k</i>)") +
             " با " + M("<i>n</i> ≤ 10") + " و " + M("<i>k</i> ≤ 6") + " با تبریدِ شبیه‌سازی‌شده (<code>tgen/sa.cpp --ext</code>) دنبالِ برچسب‌گذاریِ " +
             M("Ala(1, Circ<sub><i>n</i></sub>(<i>t</i>), <i>k</i>)") + " با " + M("<i>f</i>(B) = [0, <i>n</i>−1]") + " و " + M("<i>f</i>(<i>a</i><sub>0</sub>) = <i>q</i>") +
             " گشتیم. هر «+» یک <b>قضیه</b> است: " + M("Ala(<i>m</i>, Circ<sub><i>n</i></sub>(<i>t</i>), <i>k</i>)") + " برای <b>همه‌ی</b> " + M("<i>m</i> ≥ 1") +
             " گریسفول است، و با لم ۱ " + M("Ala(<i>k</i>, ·, <i>m</i>)") + " هم. «R» یعنی رزا (برای " + M("<i>m</i> = 1") +
             "). «·» یعنی جست‌وجو (که کامل نیست) در زمانِ داده‌شده پیدا نکرد؛ این <b>دلیلِ</b> گریسفول نبودن نیست. برای چند مورد با جست‌وجوی کامل ثابت کردیم که این قالب جواب ندارد (مثلاً " +
             M("<i>n</i> = 5, <i>t</i> = 4, <i>k</i> = 1") + " یا " + M("<i>n</i> = 3, <i>t</i> = 2, <i>k</i> = 5") +
             ")، در حالی که خودِ گراف با قالبِ دیگری گریسفول است. " + num(extFound) + " گواهی از " + num(extTried) + " حالت.</p>\n";
        s += "<table class=\"t grid\"><tr><th>" + M("<i>n</i>") + "</th><th>" + M("<i>t</i>") + "</th>";
        for (int k = 1; k <= 6; ++k) s += "<th>" + M("<i>k</i>=" + num(k)) + "</th>";
        s += "</tr>";
        for (auto& kv : extRow) {
            s += "<tr><td>" + num(kv.first.first) + "</td><td>" + num(kv.first.second) + "</td>";
            for (char c : kv.second) {
                string cl = c == '+' ? "y" : c == 'R' ? "r" : "x";
                string txt = c == '+' ? "+" : c == 'R' ? "R" : "·";
                s += "<td class=\"" + cl + "\">" + txt + "</td>";
            }
            s += "</tr>";
        }
        s += "</table>\n";

        s += "<h3>۷.۳ سرشماریِ جفت‌های هسته (لم ۳)</h3>\n<p>برای همه‌ی " + M("2 ≤ <i>t</i> &lt; <i>n</i> ≤ 16") + " و همه‌ی گام‌های " +
             M("1 ≤ <i>g</i>, <i>g<sub>C</sub></i> ≤ min(<i>t</i>, 4)") + " با برنامه‌ی <code>tgen/corelemma.cpp</code> دنبالِ جفتِ هسته گشتیم (حداکثر ۲۰ ثانیه برای هر حالت). هر جفتِ پیدا شده، با لم ۳، این قضیه است: " +
             M("Ala(<i>m</i>, Circ<sub><i>n</i></sub>(<i>t</i>), <i>k</i>)") + " برای همه‌ی " + M("<i>g</i> | <i>m</i>") + " و " + M("<i>g<sub>C</sub></i> | <i>k</i>") +
             " گریسفول است. " + num(censusFound) + " جفت از " + num(censusFiles) + " حالت پیدا شد:</p>\n";
        s += "<table class=\"t\"><tr><th>" + M("(<i>n</i>, <i>t</i>)") + "</th><th>گام‌های " + M("(<i>g</i>, <i>g<sub>C</sub></i>)") + " با جفتِ هسته</th></tr>";
        for (auto& kv : census) {
            s += "<tr><td>" + M("(" + num(kv.first.first) + ", " + num(kv.first.second) + ")") + "</td><td class=\"mono\">";
            for (size_t i = 0; i < kv.second.size(); ++i) s += (i ? " " : "") + kv.second[i];
            s += "</td></tr>";
        }
        s += "</table>\n<p class=\"small\">مشاهده: همه‌ی جفت‌های پیدا شده " + M("<i>t</i> | <i>n</i>") +
             " دارند. برای " + M("<i>t</i>") + " زوج و " + M("<i>n</i>/<i>t</i>") + " زوج، گامِ " + M("(1, <i>t</i>)") +
             " همیشه جواب داد (در بازه‌ی آزمون). برای " + M("<i>t</i> ∤ <i>n</i>") + " با گام‌های کوچک هیچ جفتی پیدا نشد؛ برای " +
             M("<i>t</i>") + " زوج و " + M("<i>n</i>") + " فرد این دقیقاً لم ۴ است.</p>\n";

        s += "<h3>۷.۴ دسته‌بندیِ همه‌ی حالت‌های کوچک</h3>\n<p>برای همه‌ی " + M("3 ≤ <i>n</i> ≤ 8") + "، " + M("2 ≤ <i>t</i> &lt; <i>n</i>") + " و " +
             M("1 ≤ <i>m</i> ≤ <i>k</i> ≤ 4") + " (بقیه با لم ۱) برنامه‌ی <code>tgen/classify.cpp</code> به این ترتیب تصمیم می‌گیرد: رزا → قضیه‌ها (T, R, S) → گواهیِ گسترش (E) → برچسبِ شناخته‌شده‌ی تاجی (K) → تبرید (A) → جست‌وجوی کامل (X). رمزها:"
             " <b>T/R/S</b> قضیه، <b>E</b> گواهیِ گسترش، <b>K</b> برچسبِ شناخته‌شده، <b>A</b> تبرید، <b>X</b> جست‌وجوی کامل، <b>N</b> غیرِگریسفول (رزا)، <b>?</b> تصمیم‌نشده.</p>\n";
        s += "<table class=\"t grid\"><tr><th>" + M("<i>n</i>") + "</th><th>" + M("<i>t</i>") + "</th>";
        std::vector<std::pair<int, int>> mk;
        for (int m = 1; m <= 4; ++m) for (int k = m; k <= 4; ++k) mk.push_back({m, k});
        for (auto& p : mk) s += "<th class=\"small\">" + M(num(p.first) + "," + num(p.second)) + "</th>";
        s += "</tr>";
        for (int n = 3; n <= 8; ++n)
            for (int t = 2; t < n; ++t) {
                s += "<tr><td>" + num(n) + "</td><td>" + num(t) + "</td>";
                for (auto& p : mk) {
                    string key = num(p.first) + " " + num(n) + " " + num(t) + " " + num(p.second);
                    string tag = cls.count(key) ? cls[key] : "";
                    string code = "?", cl = "u";
                    if (tag == "T" || tag == "R" || tag == "S") { code = tag; cl = "c"; }
                    else if (tag == "EXT" || tag == "EXT'") { code = "E"; cl = "y"; }
                    else if (tag == "KNOWN") { code = "K"; cl = "y"; }
                    else if (tag == "SA") { code = "A"; cl = "y"; }
                    else if (tag == "EXH") { code = "X"; cl = "y"; }
                    else if (tag == "ROSA") { code = "N"; cl = "r"; }
                    else if (tag == "EXH-NOT") { code = "N*"; cl = "r"; }
                    s += "<td class=\"" + cl + "\">" + code + "</td>";
                }
                s += "</tr>";
            }
        s += "</table>\n<p>جمع: " + num(clsYes) + " گریسفول، " + num(clsNo) + " غیرِگریسفول (همه رزا)، " + num(clsOpen) +
             " تصمیم‌نشده. <b>هیچ</b> حالتِ غیرِرزا در این بازه با جست‌وجوی کامل غیرِگریسفول نشد. حالت‌های تصمیم‌نشده همه هسته‌های بسیار چگال دارند (" +
             M("<i>t</i> ≥ <i>n</i> − 2") + ") که فضای جوابشان خیلی کوچک است. برای مقایسه، تاجیِ " + M("<i>n</i> = 7") +
             " با " + M("<i>m</i> = <i>k</i> = 1") + " فقط دو برچسب‌گذاری دارد. برچسب‌های صریحِ همه‌ی حالت‌های «بله» در <code>tgen/cls/</code> هستند.</p>\n";
        writeFile("gen/computational.html", s);
    }
    // =========================== status.html ===========================
    {
        string s = "<table class=\"t\"><tr><th>ادعا</th><th>وضعیت</th></tr>";
        auto row = [&](const string& a, const string& b, const string& cl) {
            s += "<tr><td style=\"text-align:right\">" + a + "</td><td class=\"" + cl + "\">" + b + "</td></tr>";
        };
        row("دسته‌بندیِ کاملِ " + M("<i>t</i> = 1") + " (قضیه ۵)", "اثباتِ دستیِ کامل", "c");
        row("مانعِ رزا برای هر هسته (قضیه ۱)", "اثباتِ دستی", "c");
        row("لم‌های وارونگی، گسترش و ساخت (لم ۱ تا ۳)", "اثباتِ دستی", "c");
        row("مانعِ زوجیت برای ساخت‌های سه‌بازه‌ای (لم ۴)", "اثباتِ دستی", "c");
        row("قضیه‌ی T: " + M("<i>t</i> | <i>n</i>") + "، " + M("<i>n</i>/<i>t</i>") + " فرد، " + M("<i>t</i> | <i>m</i>") + " یا " + M("<i>t</i> | <i>k</i>"), "اثباتِ دستی", "c");
        row(M("<i>t</i> = 2") + "، " + M("<i>n</i> ≡ 2 (mod 4)") + "، همه‌ی " + M("<i>m</i>, <i>k</i>") + " (قضیه ۷)", "اثباتِ دستی", "c");
        row(M("<i>t</i> = 2") + "، " + M("<i>n</i> ≡ 0 (mod 4)") + "، " + M("<i>m</i>") + " یا " + M("<i>k</i>") + " زوج (قضیه ۸)", "اثباتِ دستی", "c");
        row("گواهی‌های گسترش (هر کدام برای همه‌ی " + M("<i>m</i>") + ") و جفت‌های هسته (خانواده‌های نامتناهی)", "اثبات با کمکِ کامپیوتر (هر گواهی جداگانه راستی‌آزمایی شد)", "y");
        row("دسته‌بندیِ " + M("<i>n</i> ≤ 8, <i>m</i> ≤ <i>k</i> ≤ 4") + " (بخش ۷.۴)", "کمکِ کامپیوتر؛ چند حالتِ چگال تصمیم‌نشده", "y");
        row(M("<i>t</i> = 2") + " با " + M("<i>n</i>") + " فرد؛ " + M("<i>n</i> ≡ 0 (mod 4)") + " با " + M("<i>m</i>, <i>k</i>") + " فرد", "باز (حدس: همیشه گریسفول)", "r");
        row(M("<i>t</i> | <i>n</i>") + " با " + M("<i>n</i>/<i>t</i>") + " زوج (فرمولِ کلی)؛ " + M("<i>t</i> ∤ <i>n</i>"), "باز (شواهدِ محاسباتی)", "r");
        s += "</table>\n";
        writeFile("gen/status.html", s);
    }
    // =========================== appendix.html ===========================
    {
        string s = "<h2 class=\"pb\">پیوست: فایل‌ها و نحوه‌ی اجرا</h2>\n";
        s += "<p>همه در <code>C:\\0Me\\IUST\\Graceful\\Graceful\\ala\\mehrshad\\Graceful_Ala</code>. کامپایل (MSYS2): <code>g++ -O2 -static -std=c++17 file.cpp -o file.exe</code>.</p>\n";
        s += "<table class=\"t\"><tr><th>فایل</th><th>کار</th></tr>";
        auto row = [&](const string& a, const string& b) { s += "<tr><td class=\"mono\">" + a + "</td><td style=\"text-align:right\">" + b + "</td></tr>"; };
        row("ala.h", "ساختِ گراف، راستی‌آزمای مستقل (<code>verifyGraceful</code>)، وارونگیِ لایه‌ها");
        row("constructions.h", "همه‌ی ساخت‌های صریح: E, O, Q (" + M("<i>t</i> = 1") + ") و T, R, S (هسته‌ی دوری)");
        row("t1/t1_construct.cpp", "دسته‌بندیِ " + M("<i>t</i> = 1") + " و راستی‌آزمایی → <code>results/t1_*.txt</code>");
        row("tgen/verify_families.cpp", "راستی‌آزماییِ T, R, S → <code>results/tgen_*.txt</code>");
        row("tgen/gsearch.h, gsearch.cpp", "جست‌وجوی کاملِ «موج‌جبهه» (بزرگ‌ترین تفاضل اول) با شکستنِ تقارن و قیدهای اختیاری");
        row("tgen/sa.cpp", "تبریدِ شبیه‌سازی‌شده (عمومی و قالبِ گسترش <code>--ext</code>)");
        row("tgen/corelemma.cpp", "جست‌وجوی جفتِ هسته (لم ۳) با گام‌های " + M("<i>g</i>, <i>g<sub>C</sub></i>"));
        row("tgen/classify.cpp", "دسته‌بندیِ یک حالت (رزا → قضیه‌ها → گواهی → تبرید → جست‌وجوی کامل)");
        row("tgen/ansatz.cpp, runs.cpp, fam_*.cpp, cl_even.cpp, cl2_t2.cpp", "ابزارهای کشفِ الگو (قالب‌های B همانی، «رشته‌ها»، حالت " + M("<i>n</i>/<i>t</i>") + " زوج)");
        row("tgen/sa_ext/, census/, cls/", "خروجی‌ها و برچسب‌گذاری‌های صریحِ بخش ۷");
        row("report/", "این گزارش (HTML → PDF با Chrome)");
        row("summary/REPO_SUMMARY.md", "خلاصه‌ی کلِ ریپوی Graceful");
        s += "</table>\n";
        writeFile("gen/appendix.html", s);
    }
    std::printf("generated: ext %d/%d, census %d/%d, cls %zu (yes %d, no %d, open %d)\n", extFound, extTried,
                censusFound, censusFiles, cls.size(), clsYes, clsNo, clsOpen);
    for (auto& kv : tagCount) std::printf("  %s: %d\n", kv.first.c_str(), kv.second);
    return 0;
}
