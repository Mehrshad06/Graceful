# Conditional normalized-R extension of one cycle by four vertices per side

Date: 2026-11-14. The operation here is a rigorously checkable construction when its finite local conditions hold. Existence of suitable insertion cuts and a path for every input core has **not** been proved.

Use the normalized R formulation of PROOFS_R_trades.md: n=2r, r odd, B labels b=0,...,2r-1, r C labels u=0,...,r-1 in each color, and edge quantities K+u-b=[1,2r] separately in each color, K=(3r+1)/2.

Choose 0<=b1<=b2<=2r and, independently for each C color, 0<=c1<=c2<=r. Map old labels to

    b'=b+2*[b>=b1]+2*[b>=b2],
    u'=u+[u>=c1]+[u>=c2].

Add four new B vertices with labels b1,b1+1,b2+2,b2+3. In each C color add two new vertices with labels c1,c2+1. The B set is now exactly [0,2r+3]; each color's C set is [0,r+1]. The new normalized constant is K'=K+3.

Remove one old edge (b,c). Require that all retained edge quantities K'+u'-b' are distinct within their colors and belong to [1,2r+4]. Let M_0,M_1 be the missing quantities in each color. Next select a path

    old-b, new-C, new-B, new-C, new-B, new-C, new-B, new-C, new-B, old-c

using each new B and each new C exactly once. Require its nine colored quantities to be exactly M_0 and M_1, each once. Under these conditions every normalized difference [1,2r+4] is present once in each color.

The original core was simple and 2-regular. Replacing one edge by this internally new nine-edge path preserves simplicity and degree two. Its affected component grows by four B and four C vertices, so its half-length increases by four; all other components retain their half-lengths. The normalized-R transfer theorem then gives explicit graceful Ala labels for every m,k>=1. No extra search in those outer parameters is needed.

edge_path_padding.py searches these finite conditions. Its original single-cut version inserted a contiguous four-label B block and contiguous two-label blocks in each C color, and all inspected cases failed that narrower template. Splitting the inserted labels into two blocks exposed valid extensions for most inspected certificate/component pairs; these are saved in results/edge_path_padding_split.json. verify_edge_path_padding.py checks their normalized identities, the claimed cycle change, and complete Ala graphs independently. Counts are in results/edge_path_padding_verified.json.

Success proves only the displayed extension instance and its all-m,k transfer. Failure of either insertion template proves no graph nongracefulness. A universal existence theorem for the local cuts/path, or a stable class of certificates closed under this operation, remains an open step in this research.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
