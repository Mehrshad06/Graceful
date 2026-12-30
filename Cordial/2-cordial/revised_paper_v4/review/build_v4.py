"""Surgical, reproducible edits to the recorded bilingual v3 manuscript."""
from pathlib import Path
import re

ROOT=Path(__file__).resolve().parents[1]
BASE=ROOT.parent/'revised_paper_v3'

ABSTRACT_EN=r'''We study cordial labelings of the four-partite graph $\Ala(m,G,k)$, whose outer complete bipartite blocks are joined by a fixed simple $t$-regular bipartite connector $G$ with $n$ vertices in each part. An exact cardinality-constrained subset-sum criterion replaces independently prescribed neighbor profiles. A no-gap lemma supplies the required cut targets and proves the full classification for every circulant connector. For arbitrary fixed connectors, cubic selection and a variance construction show that the two classical parity obstructions are the only exceptions for $t\in\mathcal D_n=\{0,1,2,3,4,n-4,n-3,n-2,n-1,n\}\cap[0,n]$. In particular, all inner orders $n\le9$ are classified. The quartic argument constructs a half-sized target, also proving complementary degree $n-4$, and admits a polynomial conditional-expectation implementation. We report bounded exhaustive and sampled verification, including direct witnesses at the first remaining degree $n=10,t=5$. A symmetric design illustrates why variance minimization alone cannot settle the remaining conjecture for arbitrary connectors.'''
ABSTRACT_FA=r'''برچسب‌گذاری کوردیال گراف چهاربخشی $\Ala(m,G,k)$ را مطالعه می‌کنیم؛ دو بلوک دوبخشی کامل بیرونی با اتصال‌دهندهٔ دوبخشی ساده، ثابت و $t$‌منتظم $G$ با $n$ رأس در هر بخش به هم وصل‌اند. معیار دقیق جمع زیرمجموعه با اندازهٔ ثابت، جایگزین تجویز مستقل الگوهای همسایگی می‌شود. لم نبود شکاف هدف‌های برش را می‌سازد و طبقه‌بندی کامل هر اتصال‌دهندهٔ چرخشی را می‌دهد. برای اتصال‌دهندهٔ ثابت دلخواه، انتخاب سه‌منتظم و ساخت واریانسی ثابت می‌کنند در $t\in\mathcal D_n=\{0,1,2,3,4,n-4,n-3,n-2,n-1,n\}\cap[0,n]$ فقط دو مانع کلاسیک زوجیت استثنا هستند؛ بنابراین تمام اندازه‌های میانی $n\le9$ طبقه‌بندی می‌شوند. استدلال چهارمنتظم یک هدف نیمه‌اندازه می‌سازد و درجهٔ متمم $n-4$ را نیز اثبات می‌کند؛ پیاده‌سازی چندجمله‌ای با امید شرطی ممکن است. بررسی جامع محدود و آزمون‌های نمونه‌ای، شامل شاهدهای مستقیم در اولین درجهٔ باقی‌ماندهٔ $n=10,t=5$، گزارش می‌شوند. یک طرح متقارن نشان می‌دهد چرا کمینه‌سازی واریانس به‌تنهایی حدس باقی‌مانده برای اتصال‌دهنده‌های دلخواه را حل نمی‌کند.'''

REMARK_EN=r'''\resulthead{res:design}{Remark}{ (a symmetric-design barrier to variance minimization)}
Take the circulant incidence graph of the symmetric Hadamard design $(11,5,2)$ with $N(b_i)=i+\{1,3,4,5,9\}$ modulo eleven. Every pair of columns has two common neighbors, so every five-set has $\Phi=5\cdot5+2\cdot5\cdot4=65$ and is a global minimizer. For $T=\{0,1,2,6,9\}$ the row counts are two except for $r_8=5$. All entries are $2$ modulo three; sums of six entries are only $12$ or $15$, missing the row-$Q$ target $h^*=14$. Exchanging $0$ for $3$ preserves $\Phi$ and gives $(3,2,2,2,2,3,1,1,4,3,2)$; the first six rows sum to fourteen. Thus some global minimizers fail the target, although this example has a successful equal-potential exchange. Neither a counterexample to cordiality nor a proof that one exchange always suffices is claimed.

'''
REMARK_FA=r'''\resulthead{res:design}{تذکر}{ (مانع طرح متقارن برای کمینه‌سازی واریانس)}
گراف وقوع چرخشی طرح متقارن هادامارد $(11,5,2)$ را با $N(b_i)=i+\{1,3,4,5,9\}$ به پیمانهٔ یازده بگیرید. هر دو ستون دو همسایهٔ مشترک دارند، پس هر مجموعهٔ پنج‌عضوی $\Phi=5\cdot5+2\cdot5\cdot4=65$ دارد و کمینه‌کنندهٔ سراسری است. برای $T=\{0,1,2,6,9\}$ تمام شمارها دو، جز $r_8=5$، هستند. همهٔ درایه‌ها به پیمانهٔ سه برابر دو هستند و جمع شش عضو فقط $12$ یا $15$ است؛ هدف سطر $Q$ یعنی $h^*=14$ حاصل نمی‌شود. تعویض $0$ با $3$ پتانسیل را حفظ می‌کند و بردار $(3,2,2,2,2,3,1,1,4,3,2)$ را می‌دهد؛ جمع شش سطر نخست چهارده است. پس بعضی کمینه‌کننده‌های سراسری هدف را نمی‌سازند، هرچند در این مثال یک جابه‌جایی هم‌پتانسیل موفق است. نه مثال نقض کوردیال بودن و نه اثبات کافی‌بودن همیشگی یک جابه‌جایی ادعا می‌شود.

'''

COMPUTE_EN=r'''\paragraph{No-gap enumeration and global-potential samples.}
An independent row recursion enumerates all $439{,}024$ labeled regular binary matrices with $n\le6$, without quotienting by isomorphism. It tests every subset of each valid size $\lfloor n/2\rfloor$ and $\lfloor n/2\rfloor-1$ until a no-gap witness is found. The negative size at $n=1$ is omitted. No failures occur. The totals over degrees for $n=1,\ldots,6$ are $2,4,14,140,4322,434542$. A separate Python enumeration agrees through $n=5$. This supports, but does not prove, universal no-gap existence.

On a further collection of $2740$ connector inputs, including $2328$ switched random inputs, global minimization evaluates all $304{,}928{,}696$ subsets of the prescribed sizes. The collection includes disconnected graphs, blow-ups, symmetric designs and samples through $n=24$; most inputs have $8\le n\le24$, with smaller structural controls included. Inputs are not asserted to be distinct or pairwise non-isomorphic, and the switch-chain distribution is not uniform. Among $663{,}814$ global minimizers, $70$ fail the target; all $70$ admit an equal-potential one-exchange repair. This is bounded evidence, not a general exchange theorem.

For this revision, a separate recurrence implementation recovers and directly recounts every permitted outer base $22,12,11,21$ on all $2740$ inputs, using the transpose when row $R$ requires it. There are $10{,}348$ positive witnesses and $612$ instances excluded by the proved parity obstructions, with zero discrepancy from the two-family prediction. In the first open case $n=10,t=5$, $26$ inputs give $78$ positive base witnesses; the $26$ base-$11$ instances belong to Family I. Thus ``zero discrepancy'' does not mean every tested instance is cordial.

The final check also recounts $7458$ positive base witnesses for all $2046$ circulant difference sets through $n=10$, checks the design example below, and reruns the conditional-expectation construction on $560$ quartic inputs through $n=64$. The latter gives $2240$ complementary and $1979$ quartic positive base witnesses in the recorded independent run. These experiments check implementations and provide finite evidence in the remaining range; they do not prove Conjecture~\ref{res:conj}.

'''
COMPUTE_FA=r'''\paragraph{شمارش بدون شکاف و نمونه‌های پتانسیل سراسری.}
یک بازگشت مستقل سطری، تمام $439{,}024$ ماتریس دودویی منتظم برچسب‌دار با $n\le6$ را بدون حذف همریختی تولید می‌کند. زیرمجموعه‌های هر اندازهٔ معتبر $\lfloor n/2\rfloor$ و $\lfloor n/2\rfloor-1$ تا یافتن شاهد بدون شکاف بررسی می‌شوند؛ اندازهٔ منفی در $n=1$ حذف می‌شود. شکستی رخ نمی‌دهد. مجموع تعدادها روی درجات برای $n=1,\ldots,6$ برابر $2,4,14,140,4322,434542$ است. شمارش مستقل پایتون تا $n=5$ موافق است. این نتیجه پشتیبان وجود همگانی مجموعهٔ بدون شکاف است، نه اثبات آن.

در مجموعهٔ دیگری از $2740$ ورودی اتصال‌دهنده، شامل $2328$ ورودی تصادفی با جابه‌جایی یال، کمینه‌سازی سراسری تمام $304{,}928{,}696$ زیرمجموعهٔ اندازه‌های تعیین‌شده را ارزیابی می‌کند. مجموعه شامل گراف‌های ناهمبند، گسترش‌های بلوکی، طرح‌های متقارن و نمونه‌ها تا $n=24$ است؛ بیشتر ورودی‌ها $8\le n\le24$ دارند و کنترل‌های ساختاری کوچک‌تر نیز هستند. متمایز یا ناهمریخت‌بودن ورودی‌ها ادعا نمی‌شود و توزیع زنجیرهٔ جابه‌جایی یکنواخت نیست. از $663{,}814$ کمینه‌کنندهٔ سراسری، $70$ مورد هدف را نمی‌سازند؛ هر $70$ مورد با یک جابه‌جایی هم‌پتانسیل اصلاح می‌شوند. این شواهد محدود است، نه قضیهٔ عمومی جابه‌جایی.

برای این ویرایش، پیاده‌سازی جداگانهٔ بازگشت، هر پایهٔ مجاز $22,12,11,21$ را روی تمام $2740$ ورودی بازیابی و مستقیماً بازشماری می‌کند؛ در سطر $R$ از ترانهادهٔ لازم استفاده می‌شود. تعداد $10{,}348$ شاهد مثبت و $612$ موردِ ردشده با موانع زوجیت اثبات‌شده داریم و مغایرت با پیش‌بینی دو خانواده صفر است. در اولین حالت باز $n=10,t=5$، تعداد $26$ ورودی، $78$ شاهد مثبت می‌دهند؛ $26$ مورد پایهٔ $11$ عضو خانوادهٔ اول‌اند. پس «مغایرت صفر» به معنی کوردیال‌بودن تمام نمونه‌ها نیست.

کنترل نهایی همچنین $7458$ شاهد مثبت را برای تمام $2046$ مجموعهٔ اختلاف چرخشی تا $n=10$ بازشماری می‌کند، مثال طرح در ادامه را می‌سنجد و ساخت امید شرطی را روی $560$ ورودی چهارمنتظم تا $n=64$ دوباره اجرا می‌کند. در اجرای مستقل ثبت‌شده، ساخت اخیر $2240$ شاهد مثبت متمم و $1979$ شاهد مثبت چهارمنتظم می‌دهد. این آزمایش‌ها پیاده‌سازی‌ها را کنترل می‌کنند و در بازهٔ باقی‌مانده شواهد متناهی‌اند؛ حدس~\ref{res:conj} را اثبات نمی‌کنند.

'''

def build(lang):
    text=(BASE/f'Ala_Graph_revised_{lang}.tex').read_text(encoding='utf-8')
    en=lang=='en'
    oldquartic='\\textbf{Theorem 3.14b' if en else '\\textbf{قضیهٔ ۳٫۱۴ب'
    summary='\\subsection{Classification summary}' if en else '\\subsection{جدول جمع‌بندی طبقه‌بندی}'
    start=text.index(oldquartic);end=text.index(summary,start)
    text=text[:start]+(ROOT/f'review/quartic_{lang}.tex').read_text(encoding='utf-8').rstrip()+'\n\n'+text[end:]
    text=text.replace('\\subsubsection{Quartic connectors}\n','').replace('\\subsubsection{اتصال‌دهنده‌های چهارمنتظم}\n','')
    cubic='\\subsection{Degrees three and four}' if en else '\\subsection{درجات سه و چهار}'
    text=text.replace(cubic,(ROOT/f'review/tools_{lang}.tex').read_text(encoding='utf-8').rstrip()+'\n\n'+
                      ('\\subsection{Cubic connectors and their complements}\\label{sec:cubic}' if en else '\\subsection{اتصال‌دهنده‌های سه‌منتظم و متمم آن‌ها}\\label{sec:cubic}'))
    text=text.replace('0,1,2,3,4,n-3,n-2,n-1,n','0,1,2,3,4,n-4,n-3,n-2,n-1,n')
    text=text.replace('n\\le8','n\\le9').replace('n\\ge9','n\\ge10').replace('5\\le t\\le n-4','5\\le t\\le n-5')
    text=re.sub(r'(?<=\\begin\{abstract\})[\s\S]*?(?=\\end\{abstract\})',lambda m:'\n'+(ABSTRACT_EN if en else ABSTRACT_FA)+'\n',text)
    if en:
        text=text.replace('For degree four, small subsets with a prescribed number of actual edges replace the unsupported row choices.',
                          'The no-gap interval lemma supplies a common selection tool, while a hypergeometric variance bound gives a direct quartic target and its complementary target.')
        text=text.replace('Cycle words, cubic weight selection and actual-subset constructions for degree four give explicit witnesses.',
                          'Cycle words, cubic weight selection and a variance construction for degree four and its complement give explicit witnesses. The no-gap lemma also classifies every circulant connector in every degree.')
    else:
        text=text.replace('در درجهٔ چهار، زیرمجموعه‌های کوچک با تعداد معین یال واقعی جایگزین انتخاب‌های اثبات‌نشدهٔ سطری می‌شوند.',
                          'لم بازهٔ بدون شکاف ابزار انتخاب مشترک می‌دهد و کران واریانس فوق‌هندسی هدف مستقیم چهارمنتظم و متمم آن را می‌سازد.')
        text=text.replace('رشته‌های دوری، انتخاب وزن سه‌منتظم و ساخت زیرمجموعه‌های واقعی برای درجهٔ چهار شاهدهای صریح می‌دهند.',
                          'رشته‌های دوری، انتخاب وزن سه‌منتظم و ساخت واریانسی درجهٔ چهار و متمم آن شاهدهای صریح می‌دهند. لم نبود شکاف نیز هر اتصال‌دهندهٔ چرخشی را در تمام درجات طبقه‌بندی می‌کند.')
    # Replace superseded computational interpretation, preserving the original data.
    if en:
        text=text.replace('This bounded success does not prove the missing universal target statement.',
                          'These earlier samples now check the target proved in Theorem~\\ref{res:half}.')
        text=text.replace('The inequalities in Theorem~3.14b, rather than a finite bound on tests, justify all orders.',
                          'The earlier construction and its residue bounds are retained in the verification archive; the present proof uses Lemmas~\\ref{res:variance} and \\ref{res:zero}.')
        text=text.replace('\\paragraph{Sample evidence for the new first open degree.}', '\\paragraph{Earlier complementary-degree samples.}')
        text=text.replace('The first remaining degree is $n=9,t=5$. We test', 'At the now-proved complementary degree $n=9,t=5$, we retain tests of')
        text=text.replace('These results are bounded evidence for Conjecture~4.1, and give no general proof for degree five.',
                          'These results now check the proved degree $n-4$; the genuinely open degree-five samples below start at $n=10$.')
    else:
        text=text.replace('این موفقیت محدود، گزارهٔ وجود همگانی هدف را ثابت نمی‌کند.', 'این نمونه‌های قبلی اکنون هدف اثبات‌شده در قضیهٔ~\\ref{res:half} را کنترل می‌کنند.')
        text=text.replace('\\paragraph{شواهد نمونه‌ای برای اولین درجهٔ باز جدید.}', '\\paragraph{نمونه‌های قبلی درجهٔ متمم.}')
        text=text.replace('اولین درجهٔ باقی‌مانده $n=9,t=5$ است.', 'درجهٔ متمم $n=9,t=5$ اکنون اثبات شده است.')
        text=text.replace('این موفقیت محدود، گزارهٔ عمومیِ اثبات‌نشدهٔ هدف را ثابت نمی‌کند.',
                          'این نمونه‌های قبلی اکنون هدف اثبات‌شده در قضیهٔ~\\ref{res:half} را کنترل می‌کنند.')
        text=text.replace('نامساوی‌های قضیهٔ ۳٫۱۴ب اعتبار تمام اندازه‌ها را توجیه می‌کنند.',
                          'ساخت قبلی و کران‌های باقی‌مانده‌ای آن در بایگانی محاسبات حفظ شده‌اند؛ اثبات فعلی از لم‌های~\\ref{res:variance} و \\ref{res:zero} استفاده می‌کند.')
        text=text.replace('این نتیجه شواهد محدود برای حدس ۴٫۱ است و اثبات عمومی درجهٔ پنج به دست نمی‌دهد.',
                          'این نتایج اکنون درجهٔ اثبات‌شدهٔ $n-4$ را کنترل می‌کنند؛ نمونه‌های واقعاً باز درجهٔ پنج در ادامه از $n=10$ شروع می‌شوند.')
    # Insert final computation before the conclusion and structural remark before the conjecture.
    section='\\section{Conclusion}' if en else '\\section{نتیجه‌گیری}'
    text=text.replace(section,(COMPUTE_EN if en else COMPUTE_FA)+section)
    conjecture='\\textbf{Conjecture 4.1.}' if en else '\\textbf{حدس ۴٫۱.}'
    text=text.replace(conjecture,(REMARK_EN if en else REMARK_FA)+conjecture)
    # Update the classification proof, which previously referred to removed statements.
    if en:
        old=r'\pf Apply Propositions 3.6 and 3.7 for exclusion and Theorems 3.8, 3.9, 3.14, Corollary 3.9a and Theorems 3.14a and 3.14b for the constructions.'
        new=r'\pf Apply Propositions~\ref{res:3.6} and \ref{res:3.7} for exclusion and Theorems~\ref{res:3.8}, \ref{res:3.9}, \ref{res:3.14}, Corollary~\ref{res:3.9a}, Theorem~\ref{res:3.14a} and Corollary~\ref{res:quartic} for the constructions.'
        assert old in text;text=text.replace(old,new)
    else:
        old='\\pf برای رد از گزاره‌های ۳٫۶ و ۳٫۷ و برای ساخت از قضایای ۳٫۸، ۳٫۹، ۳٫۱۴، نتیجهٔ ۳٫۹الف و قضایای ۳٫۱۴الف و ۳٫۱۴ب استفاده کنید.'
        new=r'\pf برای رد از گزاره‌های~\ref{res:3.6} و \ref{res:3.7} و برای ساخت از قضایای~\ref{res:3.8}، \ref{res:3.9}، \ref{res:3.14}، نتیجهٔ~\ref{res:3.9a}، قضیهٔ~\ref{res:3.14a} و نتیجهٔ~\ref{res:quartic} استفاده کنید.'
        assert old in text;text=text.replace(old,new)
    # Shared automatic counter: all result types use a single section-wise sequence.
    counter=r'''
\newcounter{result}[section]
\renewcommand{\theresult}{\thesection.\arabic{result}}
\newcommand{\resulthead}[3]{\par\medskip\refstepcounter{result}\label{#1}\noindent\textbf{#2 \theresult#3.}\enspace}
'''
    text=text.replace('\\begin{document}',counter+'\\begin{document}',1)
    digits=str.maketrans('۰۱۲۳۴۵۶۷۸۹٫','0123456789.')
    def header(match):
        kind,number,title=match.groups()
        key=number.translate(digits).replace('الف','a').replace('ب','b').replace('ج','c')
        if key=='4.1':key='conj'
        title=title.rstrip('.')
        return '\\resulthead{res:'+key+'}{'+kind+'}{'+title+'}'
    if en:
        pattern=r'\\textbf\{(Proposition|Lemma|Remark|Theorem|Corollary|Example|Conjecture) ([234]\.\d+[abc]?)([^}]*)\}'
    else:
        pattern=r'\\textbf\{(گزارهٔ|لم|تذکر|قضیهٔ|نتیجهٔ|مثال|حدس) ([۲۳۴]٫[۰-۹]+(?:الف|ب|ج)?)([^}]*)\}'
    text=re.sub(pattern,header,text)
    # Protect subsection references before converting legacy result references.
    secmap={'2.1':'degrees','2.2':'parity','3.1':'counts','3.2':'outer','3.3':'families',
            '3.4':'matching','3.5':'cycles','3.6':'cubic','3.7':'summary','3.8':'examples','3.9':'computation'}
    if en:
        text=re.sub(r'Section[~ ]+([23]\.\d+)',lambda m:'Section~\\ref{sec:'+secmap[m[1]]+'}',text)
    else:
        text=re.sub(r'بخش ([۲۳]٫[۰-۹]+)',lambda m:'بخش~\\ref{sec:'+secmap[m[1].translate(digits)]+'}',text)
    known=['2.1','2.2','2.3','3.1','3.2','3.3','3.4','3.5','3.6','3.7','3.8','3.9','3.9a',
           '3.10','3.11','3.12','3.13','3.14','3.14a','3.15','3.16','3.17','3.18','4.1']
    # Removed legacy quartic references refer to the current analytic result.
    known+=['3.14b','3.14c']
    reverse_digits=str.maketrans('0123456789.','۰۱۲۳۴۵۶۷۸۹٫')
    for key in sorted(known,key=len,reverse=True):
        old=key if en else key.translate(reverse_digits).replace('a','الف').replace('b','ب').replace('c','ج')
        label={'4.1':'conj','3.14b':'quartic','3.14c':'half'}.get(key,key)
        text=re.sub(r'(?<![:\d.۰-۹٫])'+re.escape(old)+r'(?![\da-z۰-۹الفبج]|[.٫]\d)',lambda m:'\\ref{res:'+label+'}',text)
    # Add subsection labels to unchanged headings.
    enheads=['Order, size and degree distribution','Eulerian property and parity obstructions',
             'Same and opposite neighbors on a fixed connector','Reduction to the outer parity cases',
             'The two non-cordial families','Empty, complete and matching connectors','Case of even degree two',
             'Classification summary','Worked examples','Bounded exhaustive verification']
    faheads=['مرتبه، اندازه و توزیع درجات','خاصیت اویلری و موانع زوجیت','همسایه‌های هم‌برچسب و مخالف روی اتصال‌دهندهٔ ثابت',
             'کاهش به حالت‌های زوجیت بخش‌های بیرونی','دو خانوادهٔ غیرکوردیال','اتصال‌دهنده‌های تهی، کامل و تطابقی',
             'حالت درجهٔ زوج دو','جدول جمع‌بندی طبقه‌بندی','مثال‌های حل‌شده','بررسی جامع محدود']
    labels=['degrees','parity','counts','outer','families','matching','cycles','summary','examples','computation']
    for heading,label in zip(enheads if en else faheads,labels):
        text=text.replace('\\subsection{'+heading+'}','\\subsection{'+heading+'}\\label{sec:'+label+'}')
    # Retain the full cubic proof; its half-sized set is no-gap but the reflected R and complement targets need more.
    comment=(r'The counts one and two in Lemma~\ref{res:3.10} already make this half-sized $T$ no-gap for a cubic connector. We retain the weight-selection argument below because it also supplies the shifted and complementary targets, without assuming independent row choices.' if en else
             r'شمارهای یک و دو در لم~\ref{res:3.10} همین مجموعهٔ نیمه‌اندازه را برای اتصال‌دهندهٔ سه‌منتظم بدون شکاف می‌کنند. استدلال انتخاب وزن زیر حفظ می‌شود، زیرا هدف‌های جابه‌جاشده و متمم را نیز بدون فرض انتخاب مستقل سطرها می‌سازد.')
    # Insert at the displayed weight table, after the construction lemma's proof.
    pos=text.index('\\resulthead{res:3.11}')
    text=text[:pos]+comment+'\n\n'+text[pos:]
    if en:
        text=text.replace('The constructive converse holds throughout $\\mathcal D_n$.',
                          'The constructive converse holds throughout $\\mathcal D_n$, and Theorem~\\ref{res:circulant} covers every circulant connector in all degrees. Thus all $n\\le9$ are classified.')
        text=text.replace('Remark~\\ref{res:half}','Theorem~\\ref{res:half}').replace('Theorem~\\ref{res:quartic}','Corollary~\\ref{res:quartic}')
        text=text.replace('with individual instances decidable by Theorem \\ref{res:3.3}.',
                          'with individual instances decidable by Theorem \\ref{res:3.3}. For circulant connectors, Theorem~\\ref{res:circulant} replaces every $\\mathsf U$ entry by $C$.')
    else:
        text=text.replace('عکس سازنده در تمام $\\mathcal D_n$ برقرار است.',
                          'عکس سازنده در تمام $\\mathcal D_n$ برقرار است و قضیهٔ~\\ref{res:circulant} هر اتصال‌دهندهٔ چرخشی را در تمام درجات می‌پوشاند. بنابراین تمام $n\\le9$ طبقه‌بندی شده‌اند.')
        text=text.replace('\\documentclass[12pt]{article}','\\documentclass[preprint,12pt,a4paper]{elsarticle}')
        start=text.index('\\begin{center}',text.index('\\begin{document}'))
        end=text.index('\\begin{abstract}',start)
        front=r'''% Local RTL title adapter: xepersian's article title hook conflicts with elsarticle.
\begin{center}
{\Large\bfseries برچسب‌گذاری کوردیال گراف علا}\par\medskip
کیانا کرمانشاهیان، مهرشاد حسینی$^*$، مهدی علائیان\par
{\small دانشکدهٔ ریاضی و علوم کامپیوتر، دانشگاه علم و صنعت ایران، نارمک، تهران، \lr{16846-13114}، ایران}
\end{center}
\begin{NoHyper}
\begingroup\renewcommand{\thefootnote}{}
\footnotetext{نویسندهٔ مسئول با ستاره مشخص شده است. رایانامه‌ها به ترتیب نویسندگان\par
\lr{\texttt{K\_kermanshahian@mathdep.iust.ac.ir}}\par
\lr{\texttt{mehrshad\_hosseini@iust.ac.ir}}\par
\lr{\texttt{alaeiyan@iust.ac.ir}}}
\endgroup
\end{NoHyper}
'''
        text=text[:start]+front+text[end:]
        text=text.replace('\\renewcommand{\\refname}{\\rl{مراجع}}','\\renewcommand{\\refname}{\\rl{مراجع}}\n\\renewcommand{\\abstractname}{چکیده}')
        text=text.replace('\\renewcommand{\\abstractname}{چکیده}',r'''\renewcommand{\abstractname}{چکیده}
\renewenvironment{abstract}{\par\medskip\noindent\textbf{چکیده}\par\small}{\par\medskip}''')
        text=text.replace('\\textbf{#2 \\theresult#3.}','\\textbf{#2 \\lr{\\theresult}#3.}')
        text=text.replace('توضیح \\ref{res:half}','قضیهٔ \\ref{res:half}').replace('قضیهٔ \\ref{res:quartic}','نتیجهٔ \\ref{res:quartic}')
        text=text.replace('هر نمونهٔ منفرد با قضیهٔ \\ref{res:3.3} تصمیم‌پذیر است.',
                          'هر نمونهٔ منفرد با قضیهٔ \\ref{res:3.3} تصمیم‌پذیر است. برای اتصال‌دهنده‌های چرخشی، قضیهٔ~\\ref{res:circulant} تمام خانه‌های $\\mathsf U$ را با $C$ جایگزین می‌کند.')
        text=re.sub(r'\\ref\{([^}]+)\}',lambda m:r'\lr{\ref{'+m[1]+'}}',text)
    (ROOT/f'Ala_Graph_revised_{lang}.tex').write_text(text,encoding='utf-8')

if __name__=='__main__':
    build('en');build('fa')
    print('Copied and surgically integrated both v3 sources.')
