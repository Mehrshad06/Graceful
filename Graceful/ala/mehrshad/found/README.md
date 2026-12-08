# Verified graceful labelings (crown convention: A, u_0..u_{n-1}, v_0..v_{n-1}, B)

Every labeling here has been INDEPENDENTLY verified: all m = n²+n edge
differences are exactly {1,...,m}. This confirms the graph is graceful for
these n.

n=3  (m=12) : A=0  u=[10,11,12]                    v=[3,5,8]                         B=9
n=4  (m=20) : A=0  u=[17,18,19,20]                 v=[4,7,9,13]                      B=6
n=5  (m=30) : A=0  u=[30,29,28,25,24]              v=[2,16,9,11,23]                  B=12
n=7  (m=56) : A=55 u=[0,16,2,4,28,38,26]           v=[12,56,41,7,49,48,40]           B=6   (collaborator; see n7.txt)
n=8  (m=72) : A=72 u=[0,14,63,54,45,37,8,29]       v=[44,71,70,69,68,67,66,65]       B=21  (see n8.json)

Non-graceful (proven, Rosa parity): n = 2, 6, 10, 14, ...  (n ≡ 2 mod 4).

Note the recurring shape: one layer contains a long CONSECUTIVE run
(n=8: v has 71,70,...,65) and the other layer is SCATTERED. Complementing
(x -> m-x) and/or the top/bottom flip maps these into one another, which is why
the n=8 solution found by guess1 and by the wavefront solver look different but
are essentially the same labeling.
