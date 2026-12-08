# Rejected template: a two-step arithmetic progression for C

**Proposition.** For n>=3, Ala(1,C_(2n),1), or indeed Ala(1,G,1) with any 2-regular bipartite core G, has no graceful labeling satisfying all three of:

    f(A)=4n,
    f(B)={0,1,...,n-1},
    f(C)={X,X+2,...,X+2n-2}.

The ordering of the labels on G is unrestricted. This is an obstruction to a labeling template, not to gracefulness of the graph.

**Proof.** Let the sole D-label be t. Injectivity forces X>=n and t>=n. The A-B differences already use [3n+1,4n], so the 3n other differences must be exactly [1,3n].

The value t is outside [X,X+2n-2]. Otherwise either t has the same parity as X and collides with a C-label, or it lies between two consecutive C-labels and gives difference one twice.

If X=n, t cannot be below C because t>=n; hence it is above all C. Every core difference is at most 3n-2. Therefore difference 3n must come from C-D, and its largest value t-X must equal 3n. This forces t=4n, colliding with A. Thus X>=n+1.

Now every core difference is at least two. Difference one must therefore occur in C-D. As t is outside the C interval, t is one unit beyond one endpoint. The C-D differences are consequently exactly the odd numbers 1,3,...,2n-1. Difference two must be a core difference, forcing X-(n-1)<=2 and hence X=n+1.

Because every B and C has core degree two and C>B, the sum of core differences is

    2 sum_C f - 2 sum_B f = 2nX+n(n-1)=3n^2+n.

The C-D differences sum to n^2. Thus the sum of all 3n remaining edge differences is 4n^2+n, while it would have to be

    1+...+3n = (9n^2+3n)/2.

Their difference is n(n+1)/2>0, a contradiction. QED.

This explains why trying to extend the k-even construction to k=1 merely by keeping C as a step-two progression cannot work. It is valid for arbitrary core cycle partitions, so that direction should not consume additional formula-search time under these normalization assumptions.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
