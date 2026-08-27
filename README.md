# Gracefull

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
* این پوشه شامل زیرپوشه‌هایی (مانند `fixi`) نیز هست که نشان‌دهنده حالت‌های خاصی است که در آن‌ها راس‌های مشخصی را برای تست کردن از پیش فیکس کرده‌ایم.

### ۳. `guesses`
این پوشه به بررسی حدس‌ها و فرضیات ساختاری خاص در مورد برچسب‌گذاری اختصاص دارد.
* در این بخش، حدس‌هایی را که به‌طور خاص بررسی کرده‌ایم قرار داده‌ایم و برای ارزیابی هر حدس، الگوریتم‌های بهینه‌ای متناسب با همان ساختار پیاده‌سازی و ارائه شده است.

### ۴. `facts`
این پوشه شامل فکت‌ها، قضایا و لم‌های ریاضیاتی است که در طول مسیر حل مسئله در مورد ساختار گراف و ویژگی‌های برچسب‌گذاری اثبات کرده‌ایم.

---

# Graceful Graph Labeling Validation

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
## 🛠️ Technologies Used
* **C++**