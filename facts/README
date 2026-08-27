# 🕸️ Grasfull: Graceful Graph Labeling Validation

<div dir="rtl" align="right">

## 🇮🇷 توضیحات پروژه

### 📐 ساختار کلی گراف در پروژه
* یک راس بالا با نام **$A$** و درجه $n$
* $n$ راس همسایه در یک ردیف در پایین راس بالا ($u_0, u_1, \dots, u_{n-1}$)
* یک راس پایین با نام **$B$** و درجه $n$ که $n$ راس همسایه آن در یک ردیف در بالای آن قرار دارند ($v_0, v_1, \dots, v_{n-1}$)
* این دو دسته راس با هم یک گراف دوبخشی (Bipartite) تشکیل می‌دهند که در آن هر راس به $n-1$ راس از بخش روبه‌رو متصل است. راس‌های $u_i$ و $v_i$ به یکدیگر وصل نیستند (منطق این نام‌گذاری در پوشه `facts` آمده است).
* **نام‌گذاری رئوس:** $A$، مجموعه $u_0, u_1, \dots, u_{n-1}$، مجموعه $v_0, v_1, \dots, v_{n-1}$، و $B$.

## 📂 ساختار پوشه‌ها

این مخزن به چهار پوشه اصلی تقسیم شده است که هر کدام هدف مشخصی را دنبال می‌کنند:

### ۱. `all_variations_of_labeling`
این پوشه شامل کدهایی برای بررسی تمام حالات ممکن است. برنامه‌های این بخش:
* تمامی حالات برچسب‌گذاری را به ازای همه مقادیر $n$ (تعداد راس‌ها) چک می‌کنند.
* شامل کدهای بهینه‌شده‌ای برای بررسی تمام حالات به ازای مقادیر خاصی از $n$ (مانند $n=5$ و $n=7$) هستند.

### ۲. `guess_check`
این پوشه روی اعتبارسنجی حالت‌های جزئی و فیکس کردن راس‌ها تمرکز دارد.
* کد این بخش با فیکس کردن چند راس تمام حالات ممکن برای برچسب‌گذاری راس‌های باقی‌مانده را بررسی می‌کنند تا گریسفول بودن گراف در آن شرایط ارزیابی شود.
* این پوشه شامل زیرپوشه‌هایی (مانند `fix1`) نیز هست که نشان‌دهنده حالت‌های خاصی است که در آن‌ها راس‌های مشخصی را برای تست کردن از پیش فیکس کرده‌ایم.

### ۳. `guesses`
این پوشه به بررسی حدس‌ها و فرضیات ساختاری خاص در مورد برچسب‌گذاری اختصاص دارد.
* در این بخش، حدس‌هایی را که به‌طور خاص بررسی کرده‌ایم قرار داده‌ایم و برای ارزیابی هر حدس، الگوریتم‌های بهینه‌ای متناسب با همان ساختار پیاده‌سازی و ارائه شده است.

### ۴. `facts`
این پوشه شامل فکت‌ها، قضایا و لم‌های ریاضیاتی است که در طول مسیر حل مسئله در مورد ساختار گراف و ویژگی‌های برچسب‌گذاری اثبات کرده‌ایم.

---

# 🧠 حقایق و لم‌های ساختاری (Facts & Structural Lemmas)

در این بخش، لم‌ها و حقایق ریاضیاتی پایه‌ای که در تحلیل ساختار برچسب‌گذاری گریسفول این گراف به اثبات رسیده‌اند، آورده شده است. این نتایج به ما کمک می‌کنند تا فضای جستجو را بدون از دست رفتن کلیت مسئله (WLOG) به شدت کوچک کنیم.

## 💡 لم‌ها و قضایا (Lemmas)

### ۱. تعویض برچسب‌ها
اگر گراف یک برچسب‌گذاری گریسفول معتبر داشته باشد و برچسب دو رأس را با یکدیگر تعویض کنیم، همواره می‌توان برچسب سایر رئوس را نیز به شکلی متناظر بازآرایی کرد تا گراف همچنان گریسفول باقی بماند.

### ۲. جایگاه برچسب‌های $0$ و $m$
در هر برچسب‌گذاری گریسفول، قطعاً یکی از رئوس برچسب $0$ و رأس دیگری برچسب $m$ (تعداد کل یال‌ها) را خواهد داشت و این دو رأس مستقیماً با یک یال به هم متصل هستند.
> **دلیل:** اختلاف $m$ باید لزوماً در مجموعه وزن یال‌ها ساخته شود و تنها راه تولید این اختلاف، وجود یالی میان دو رأس با برچسب‌های $0$ و $m$ است.

### ۳. فیکس کردن رئوس پایه (WLOG)
با ترکیب **لم ۱** و **لم ۲**، بدون از دست رفتن کلیت مسئله می‌توان همواره فرض کرد:

$$A = 0$$
$$u_0 = m$$

این لم پایه و اساس فیکس کردن رئوس در اکثر الگوریتم‌های C++ و حدس‌های این پروژه است.

</div>

---

## 🇬🇧 English Description

This repository contains various C++ algorithms and approaches for exploring, generating, and validating **Graceful Labelings** in graphs. The project is structured into different modules based on the computational approach used to verify or discover graceful graphs.

### 📐 Overall Graph Structure
* A top vertex **$A$** with degree $n$
* $n$ neighbors of $A$ arranged in a row below it ($u_0, u_1, \dots, u_{n-1}$)
* A bottom vertex **$B$** with degree $n$, with its $n$ neighbors arranged in a row above it ($v_0, v_1, \dots, v_{n-1}$)
* These two sets of vertices form a bipartite graph where each vertex is connected to $n-1$ vertices of the opposite partition. $u_i$ and $v_i$ are not connected (the reasoning is stated in the `facts` folder).
* **Vertex Naming Convention:** $A$, $u_0, u_1, \dots, u_{n-1}$, $v_0, v_1, \dots, v_{n-1}$, and $B$.

## 📂 Repository Structure

The repository is divided into four main directories, each serving a specific analytical purpose:

### 1. `all_variations_of_labeling`
This directory contains exhaustive search implementations. The programs here are dedicated to iterating through and checking **all possible labeling variations**. 
* Includes general algorithms that can process any given $n$.
* Includes specific optimizations for certain values of $n$ (e.g., $n=5$, $n=7$) to exhaustively validate all states.

### 2. `guess_check`
This folder focuses on partial state validation and vertex fixing. 
* The core algorithm allows you to **fix the labels of a specific subset of vertices**, and then systematically generate and check all possible labeling permutations for the remaining unfixed vertices to see if the resulting graph is graceful.
* It also contains specific subdirectories (like `fix1`) which represent distinct cases and scenarios where certain vertices were pre-fixed for testing.

### 3. `guesses`
This directory is dedicated to testing specific hypotheses and structured guesses regarding graceful labelings.
* Instead of brute-forcing all possibilities, the codes here represent **custom, optimized algorithms** tailored specifically to evaluate distinct structural guesses efficiently.

### 4. `facts`
This directory contains the mathematical facts, lemmas, and structural proofs developed and verified throughout the exploration of this graph problem.

---

# 🧠 Facts & Structural Lemmas

This section outlines the foundational mathematical facts and lemmas proven during the structural analysis of this graph's graceful labeling. These results significantly reduce the computational search space without loss of generality (WLOG).

## 💡 Lemmas & Theorems

### 1. Label Swapping
If the graph has a valid graceful labeling and the labels of two vertices are swapped, the remaining labels can always be correspondingly rearranged such that the graph remains graceful.

### 2. The $0$ and $m$ Labels
In any graceful labeling, exactly one vertex will have the label $0$ and another will have the label $m$ (the total number of edges). These two vertices must be directly connected by an edge.
> **Proof:** An edge weight of $m$ must exist in the set of all edge weights. The only way to achieve an absolute difference of $m$ is by having an edge connect the vertices labeled $0$ and $m$.

### 3. Base Vertex Fixing (WLOG)
Combining **Lemma 1** and **Lemma 2**, without loss of generality, we can always assume:

$$A = 0$$
$$u_0 = m$$

This lemma forms the foundation for fixing vertices in most C++ algorithms and structural guesses within this project.

---

## 🛠️ Technologies Used
* **C++**
