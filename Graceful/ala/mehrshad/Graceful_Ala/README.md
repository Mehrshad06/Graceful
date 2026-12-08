# Graceful_Ala — گریسفول‌بودن اعلاگراف با هستهٔ تطابق (`t=1`) و دوری (`t≥2`)

این پروژه مطالعه و اثبات ریاضی برچسب‌گذاری گریسفول اعلاگراف $\mathrm{Ala}(m, \mathrm{Circ}_n(t), k)$ را انجام می‌دهد و نتیجهٔ نهایی آن در گزارش فارسی [`Graceful_Ala_fa.pdf`](Graceful_Ala_fa.pdf) گردآوری شده است.

## ساختار پوشه

| مسیر | محتوا |
|---|---|
| [`ala.h`](ala.h) | تعریف ساختار دادهٔ `Labeling`، هستهٔ دوری، وارونگی لایه‌ها (`reverseLayers`) و راستی‌آزمای مستقل یال‌به‌یال `verifyGraceful` |
| [`constructions.h`](constructions.h) | تمام ساخت‌های صریح اثبات‌شده: `constructE`، `constructO` (جدید، تکمیل‌کنندهٔ $n$ فرد)، `constructQ` برای $t=1$ و خانواده‌های `familyT`، `familyR`، `familyS` برای $t\ge 2$ |
| [`t1/`](t1) | بررسی و تأیید کامل حالت $t=1$: گریسفول $\iff \neg(n\equiv 2\pmod 4 \text{ و } m,k\text{ فرد})$ (۹۰٬۰۰۰ نمونهٔ مثبت + ۶٬۰۰۰ حالت رزا بدون خطا) |
| [`tgen/`](tgen) | ابزارهای کشف، سرشماری لم هسته (`census/`)، گواهی‌های گسترش با شبیه‌سازی تبرید (`sa_ext/`) و دسته‌بندی نمونه‌های کوچک (`cls/`) برای $t\ge 2$ |
| [`results/`](results) | خروجی‌های خلاصه و برچسب‌گذاری‌های صریح تأییدشده برای $t=1$ و خانواده‌های $T, R, S$ |
| [`report/`](report) | کد تولید و سرهم‌بندی گزارش HTML و PDF فارسی (`gen_report.cpp`, `assemble.cpp`, `graceful_ala_fa.html`) |
| [`summary/REPO_SUMMARY.md`](summary/REPO_SUMMARY.md) | خلاصهٔ جامع کل ریپازیتوری `Graceful` تا تاریخ ۲۰۲۶-۰۹-۳۰ |
| [`Graceful_Ala_fa.pdf`](Graceful_Ala_fa.pdf) | گزارش کامل فارسی |
