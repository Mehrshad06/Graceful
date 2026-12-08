# A necessary condition for a restricted scaling of the new n=4 seed

Date: 2026-11-14. This is an impossibility result for the specified labeling template only. It does not classify any Ala graph as nongraceful.

Start from the connected n=4 formula of PROOFS_n4_all_cores.md. Its C label set is {4,4k+3,4k+8,4k+9}. The small C label lies below all D labels, so this is not an eligible alpha seed. Attempt to scale it by an integer s>=1, replacing every B and C by s copies, keeping m,k fixed, with the following label sets (0<=a<s, 0<=delta<s):

    B'=[0,4s-1],
    C'_low={4s+delta+a},
    C'_high={s*c+delta-(s-1)+a : c in {4k+3,4k+8,4k+9}},
    D'_l=s(5+4l)+delta,
    A'_j=4s(k+3+j).

These AB and CD differences reproduce the s-element consecutive blocks of the original AB and CD differences. Any successful core would therefore have to reproduce the remaining core blocks. The old core differences sum to 24k+36. Their new blocks sum to

    s^2(24k+36)-4s(s-1)=(24k+32)s^2+4s.

Every C' exceeds every B', regardless of core adjacency. A 2-regular core's total difference sum must therefore be 2 sum(C')-2 sum(B'). Direct summation gives

    sum(C')=(12k+23)s^2+s+4s*delta,
    sum(B')=8s^2-2s,

and hence the core sum equals (24k+30)s^2+6s+8s*delta. Equating the required and actual sums yields

    delta=(s-1)/4.

Thus this template requires s=1 modulo four; in particular it cannot provide a general odd or even replication theorem. The congruence is not sufficient for success. Other label sets or other constructions remain possible for every excluded scaling factor. This calculation is why the new non-alpha n=4 formulas were not fed into the alpha lift lemmas.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
