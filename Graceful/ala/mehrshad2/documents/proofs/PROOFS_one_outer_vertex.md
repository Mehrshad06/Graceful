# Connected n divisible by four with one outer vertex

This is a sufficient construction for every m>=1, k=1 and connected core C_(2n), where n=4u>=4. Reversing the layers gives every m=1,k>=1. It does not settle both outer parameters odd and greater than one, or arbitrary disconnected cores.

Put r=n/2=2u and p=r/2=u. Index B,C by 0,...,n-1 with b_i adjacent to c_i,c_(i+1 mod n). Define

    f(a_j)=(4+j)n,                           0<=j<m,
    f(b_i)=i,
    f(d_0)=9r/2,
    x=7r/2, y=11r/2+1,
    f(c_i)=x+p+r-1-i                       if p<=i<p+r,
           y+p-1-i                        if 0<=i<p,
           y+p-1+n-i                      if p+r<=i<n.

All labels are integers because r is even. The low C labels form [7r/2,9r/2-1]; the high C labels form [11r/2+1,13r/2]. The sole D label lies strictly between these ranges. B is [0,2r-1], A starts at 8r, and its largest label is (m+3)n=q. These ranges are pairwise disjoint and lie in [0,q]. Thus vertex labels are injective.

For completeness the core interval calculation can be verified without any search. For a low c_j, its neighbors are b_j,b_(j-1). For p<=j<p+r the respective differences are x+p+r-1-2j and x+p+r-2j. These pairs tile [x-p-r+1,x-p+r]=[2r+1,4r]. There is no wrapped predecessor in this range.

For high j in [1,p-1] or [p+r,n-1] the two differences are consecutive, with initial values y+p-1-2j and y+p-1+n-2j respectively. They supply the intervals [y-p+1,y+p-2] and [y+p-n+1,y-p]. An empty interval is omitted. At j=0 the two wrapped differences are y+p-1 and y+p-n. The two intervals meet without a gap because n=2r. Together with the endpoints they give [y+p-n,y+p-1]=[4r+1,6r]. This calculation also covers p=1.

The D-to-low-C differences are exactly [1,r]; D-to-high-C differences are [r+1,2r]. Consequently the core and CD edges together give [1,6r]=[1,3n] once each. For a_j, differences to all B are [(3+j)n+1,(4+j)n]. These intervals tile [3n+1,(m+3)n]. Hence the entire edge difference set is [1,q] with multiplicity one, proving gracefulness.

The formula is implemented by one_outer_vertex.construct. Its independent whole-graph checks are in results/one_outer_vertex_validation.json; these checks supplement the proof rather than replace it.

This arose from the two-run macro equations in two_run_macro.py: order S1,S2,L1,L2 permits p=r/2 at k=1. Other failed macro orders are restrictions of that template, never nongracefulness certificates.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
