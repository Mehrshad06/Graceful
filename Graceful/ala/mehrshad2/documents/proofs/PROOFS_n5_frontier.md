# n=5: explicit formulas through a proved finite seed table

Both possible cores are covered for all positive m,k with min(m,k)<=6. For the connected core C10 the bound improves to min(m,k)<=8. These are unbounded theorems in the other parameter, not finite numerical censuses.

For a table row with seed size m0, fixed k and B step g, retain the displayed B,C,D and the seed A labels. For m=m0+g*a add A labels

    q0+v*g*n-e,  1<=v<=a, 0<=e<g,  q0=n(m0+k+2), n=5.

Every added block contributes exactly the next gn edge differences, because its B set is {0,g,...,g(n-1)}. All new labels exceed q0 and remain distinct. Component-wise layer reversal gives the symmetric formula. This is the outer-extension proof, not extrapolation.

For core (2,3), rows k=1 cover both m parities; their reversals also give m=1 at every k. For k=2,3,4,6 the m0=2 row covers even m and m0=3 covers odd m>=3, while m=1 is already covered. For k=5 the g=1 row covers every m directly. This proves min(m,k)<=6.

For core (5), the known one-outer and even-outer theorems handle m=1, k=1, and every even outer size. Rows k=3,5,7 cover the remaining odd m, using the one-outer theorem for m=1 when a row starts at m0=3. Reversal proves min(m,k)<=8. Larger both-odd cases remain open here.

Each seed below is an explicit finite proof certificate: the three displayed edge multisets are pairwise disjoint and their union is [1,q0]. The arrays suffice to verify each identity by integer subtraction; no search assumption is used.

## parts=[2, 3], m0=1, k=1, g=2

```text
A = [20]
B = [0, 2, 4, 6, 8]
C = [19, 15, 5, 11, 17]
D = [9]
AB differences   = [12, 14, 16, 18, 20]
core differences = [1, 3, 5, 7, 9, 11, 13, 15, 17, 19]
CD differences   = [2, 4, 6, 8, 10]
q0 = 20
```

## parts=[2, 3], m0=2, k=1, g=2

```text
A = [25, 24]
B = [0, 2, 4, 6, 8]
C = [15, 14, 9, 10, 17]
D = [7]
AB differences   = [16, 17, 18, 19, 20, 21, 22, 23, 24, 25]
core differences = [1, 4, 5, 6, 9, 11, 12, 13, 14, 15]
CD differences   = [2, 3, 7, 8, 10]
q0 = 25
```

## parts=[2, 3], m0=2, k=2, g=2

```text
A = [30, 29]
B = [0, 2, 4, 6, 8]
C = [20, 17, 5, 15, 13]
D = [1, 7]
AB differences   = [21, 22, 23, 24, 25, 26, 27, 28, 29, 30]
core differences = [1, 3, 5, 7, 9, 11, 15, 17, 18, 20]
CD differences   = [2, 4, 6, 8, 10, 12, 13, 14, 16, 19]
q0 = 30
```

## parts=[2, 3], m0=3, k=2, g=2

```text
A = [35, 34, 25]
B = [0, 2, 4, 6, 8]
C = [24, 20, 11, 17, 22]
D = [26, 12]
AB differences   = [17, 19, 21, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35]
core differences = [3, 7, 11, 13, 14, 16, 18, 20, 22, 24]
CD differences   = [1, 2, 4, 5, 6, 8, 9, 10, 12, 15]
q0 = 35
```

## parts=[2, 3], m0=2, k=3, g=2

```text
A = [35, 34]
B = [0, 2, 4, 6, 8]
C = [19, 11, 22, 29, 30]
D = [9, 14, 23]
AB differences   = [26, 27, 28, 29, 30, 31, 32, 33, 34, 35]
core differences = [9, 11, 14, 17, 18, 19, 22, 23, 24, 25]
CD differences   = [1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 13, 15, 16, 20, 21]
q0 = 35
```

## parts=[2, 3], m0=3, k=3, g=2

```text
A = [40, 39, 30]
B = [0, 2, 4, 6, 8]
C = [27, 23, 19, 3, 25]
D = [32, 7, 17]
AB differences   = [22, 24, 26, 28, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40]
core differences = [1, 3, 11, 15, 17, 19, 21, 23, 25, 27]
CD differences   = [2, 4, 5, 6, 7, 8, 9, 10, 12, 13, 14, 16, 18, 20, 29]
q0 = 40
```

## parts=[2, 3], m0=2, k=4, g=2

```text
A = [40, 39]
B = [0, 2, 4, 6, 8]
C = [15, 16, 31, 34, 30]
D = [5, 13, 35, 22]
AB differences   = [31, 32, 33, 34, 35, 36, 37, 38, 39, 40]
core differences = [13, 14, 15, 16, 22, 23, 24, 27, 28, 30]
CD differences   = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 17, 18, 19, 20, 21, 25, 26, 29]
q0 = 40
```

## parts=[2, 3], m0=3, k=4, g=2

```text
A = [45, 44, 31]
B = [0, 2, 4, 6, 8]
C = [35, 30, 19, 24, 40]
D = [14, 43, 18, 26]
AB differences   = [23, 25, 27, 29, 31, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45]
core differences = [11, 15, 18, 20, 28, 30, 32, 33, 34, 35]
CD differences   = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 13, 14, 16, 17, 19, 21, 22, 24, 26]
q0 = 45
```

## parts=[2, 3], m0=1, k=5, g=1

```text
A = [36]
B = [0, 2, 1, 3, 4]
C = [40, 39, 27, 32, 5]
D = [35, 12, 15, 18, 21]
AB differences   = [32, 33, 34, 35, 36]
core differences = [1, 2, 23, 26, 29, 31, 37, 38, 39, 40]
CD differences   = [3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 24, 25, 27, 28, 30]
q0 = 40
```

## parts=[2, 3], m0=2, k=6, g=2

```text
A = [50, 49]
B = [0, 4, 2, 6, 8]
C = [28, 19, 42, 32, 41]
D = [3, 5, 10, 21, 36, 29]
AB differences   = [41, 42, 43, 44, 45, 46, 47, 48, 49, 50]
core differences = [15, 19, 24, 26, 28, 30, 33, 34, 35, 40]
CD differences   = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 18, 20, 21, 22, 23, 25, 27, 29, 31, 32, 36, 37, 38, 39]
q0 = 50
```

## parts=[2, 3], m0=3, k=6, g=2

```text
A = [55, 54, 44]
B = [6, 8, 0, 2, 4]
C = [47, 40, 3, 45, 24]
D = [10, 36, 16, 19, 30, 22]
AB differences   = [36, 38, 40, 42, 44, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55]
core differences = [1, 3, 20, 22, 32, 34, 39, 41, 43, 45]
CD differences   = [2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 21, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 35, 37]
q0 = 55
```

## parts=[5], m0=1, k=3, g=2

```text
A = [30]
B = [0, 2, 4, 6, 8]
C = [16, 29, 25, 24, 1]
D = [26, 10, 12]
AB differences   = [22, 24, 26, 28, 30]
core differences = [5, 7, 8, 16, 18, 20, 21, 23, 27, 29]
CD differences   = [1, 2, 3, 4, 6, 9, 10, 11, 12, 13, 14, 15, 17, 19, 25]
q0 = 30
```

## parts=[5], m0=3, k=5, g=2

```text
A = [50, 49, 40]
B = [0, 2, 4, 6, 8]
C = [30, 39, 28, 15, 41]
D = [10, 43, 14, 18, 22]
AB differences   = [32, 34, 36, 38, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50]
core differences = [9, 11, 22, 24, 26, 30, 33, 35, 37, 39]
CD differences   = [1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 23, 25, 27, 28, 29, 31]
q0 = 50
```

## parts=[5], m0=3, k=7, g=2

```text
A = [60, 59, 50]
B = [0, 2, 4, 6, 8]
C = [38, 49, 36, 17, 51]
D = [10, 57, 14, 53, 18, 22, 26]
AB differences   = [42, 44, 46, 48, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60]
core differences = [11, 13, 30, 32, 34, 38, 43, 45, 47, 49]
CD differences   = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 31, 33, 35, 36, 37, 39, 40, 41]
q0 = 60
```


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
