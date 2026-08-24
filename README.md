# Grasfull

## 📂 ساختار پوشه‌ها

این مخزن به سه پوشه اصلی تقسیم شده است که هر کدام هدف مشخصی را دنبال می‌کنند:

### ۱. `all_variations_of_labeling`
این پوشه شامل کدهایی برای بررسی تمام حالات ممکن (Exhaustive Search) است. برنامه‌های این بخش:
* تمامی حالات برچسب‌گذاری را به ازای همه مقادیر $n$ (تعداد راس‌ها) چک می‌کنند.
* شامل کدهای بهینه‌شده‌ای برای بررسی تمام حالات به ازای مقادیر خاصی از $n$ (مانند $n=5$ و $n=7$) هستند.

### ۲. `guess_check`
این پوشه روی اعتبارسنجی حالت‌های جزئی و فیکس کردن راس‌ها تمرکز دارد.
* کدهای این بخش به این صورت عمل می‌کنند که برچسب چند تا از راس‌ها را فیکس (ثابت) کرده و سپس تمام حالات ممکن برای برچسب‌گذاری راس‌های باقی‌مانده (فیکس نشده) را بررسی می‌کنند تا گریسفول بودن گراف در آن شرایط ارزیابی شود.
* این پوشه شامل زیرپوشه‌هایی (مانند `fix1`) نیز هست که نشان‌دهنده حالت‌های خاصی است که در آن‌ها راس‌های مشخصی را برای تست کردن از پیش فیکس کرده‌ایم.

### ۳. `guesses`
این پوشه به بررسی حدس‌ها و فرضیات ساختاری خاص در مورد برچسب‌گذاری اختصاص دارد.
* در این بخش، حدس‌هایی را که به‌طور خاص بررسی کرده‌ایم قرار داده‌ایم و برای ارزیابی هر حدس، الگوریتم‌های بهینه‌ای متناسب با همان ساختار پیاده‌سازی و ارائه شده است.

---

# Graceful Graph Labeling Validation

This repository contains various C++ algorithms and approaches for exploring, generating, and validating **Graceful Labelings** in graphs. The project is structured into different modules based on the computational approach used to verify or discover graceful graphs.

## 📂 Repository Structure

The repository is divided into three main directories, each serving a specific analytical purpose:

### 1. `all_variations_of_labeling`
This directory contains exhaustive search implementations. The programs here are designed to iterate through and check **all possible labeling variations**. 
* Includes general algorithms that can process any given $n$.
* Includes specific optimizations for certain values of $n$ (e.g., $n=5$, $n=7$) to exhaustively validate all states.

### 2. `guess_check`
This folder focuses on partial state validation and vertex fixing. 
* The core algorithm allows you to **fix the labels of a specific subset of vertices**, and then systematically generate and check all possible labeling permutations for the remaining unfixed vertices to see if the resulting graph is graceful.
* It also contains specific subdirectories (like `fix1`) which represent distinct cases and scenarios where certain vertices were pre-fixed for testing.

### 3. `guesses`
This directory is dedicated to testing specific hypotheses and structured guesses regarding graceful labelings.
* Instead of brute-forcing all possibilities, the codes here represent **custom, optimized algorithms** tailored specifically to evaluate distinct structural guesses efficiently.

---
## 🛠️ Technologies Used
* **C++** 
