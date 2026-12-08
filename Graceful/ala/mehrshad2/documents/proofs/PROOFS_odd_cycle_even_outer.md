# Connected n=5 and n=11 with an even outer size

Date: 2026-11-14. **Theorem:** For n=5 or n=11 and every m,k>=1 such that m is even or k is even, Ala(m,C_(2n),k) is graceful by the formulas below. The already proved one-outer-vertex theorem also covers m=1 or k=1. Both-odd m,k>1 and disconnected cores of these n values are not settled by this theorem.

All core indices are zero-based, b_i~c_i,c_(i+1 mod n). We give m=2 seeds for k>=2, then extend m by pairs. Reversing the four layers gives the case of even k.

## 1. n=5, the explicit seed

For m=2,k>=2 use

    A=[5k+20,5k+19],
    B=[0,4,8,2,6],
    C=[5k+3,5k+10,5,5k+9,5k+6],
    D=[1] union {11+5l:0<=l<k-1}.

Vertex labels are distinct: B uses 0,2,4,6,8; the low C label is 5 and the exceptional D label is 1. The D progression starts at 11 and ends at 5k+1. High C labels are 5k+3,5k+6,5k+9,5k+10, all above this progression for k>=2. Both A labels are still higher. The maximum is q=5k+20.

The low C has core differences {1,3} and difference 4 to d=1. Its differences to the D progression are 6,11,...,5k-4. The four high C vertices' progression differences, in increasing order, are

    2,7,...,5k-8;
    9,14,...,5k-1;
    8,13,...,5k-2;
    5,10,...,5k-5.

Together with {1,3,4}, these give [1,5k] with exactly {5k-3,5k} omitted. This statement holds at k=2, when each progression has one entry.

The four high C vertices' core differences are

    c_0: {5k+3,5k-3},
    c_1: {5k+10,5k+6},
    c_3: {5k+1,5k+7},
    c_4: {5k+4,5k}.

Their differences to d=1 are 5k+2,5k+9,5k+8,5k+5. Thus these twelve edges give {5k-3,5k} union [5k+1,5k+10]. The AB differences are [5k+11,5k+20]. Every difference 1,...,q occurs once, proving the seed.

## 2. n=11, the explicit seed

For m=2,k>=2 use

    A=[11k+44,11k+43],
    B=[0,2,4,6,8,10,12,14,16,18,20],
    C=[11k+13,11k+22,11k+23,11k+16,11k+7,
       11,11k+19,3,11k+20,11k+21,13],
    D=[5] union {25+11l:0<=l<k-1}.

The three constant C labels 3,11,13 are odd and distinct from B, d=5 and the progression. The progression starts at 25 and ends at 11k+3. High C labels start at 11k+7, and their maximum is 11k+23. A starts at 11k+43, so all vertices are distinct and in [0,11k+44].

Here is a short finite residue verification. The eleven progression strips have starts, in C order,

    10,19,20,13,4,14,16,22,17,18,12.

Modulo eleven these are all residues exactly once. In residue r=1,...,11 the start is r+11*u_r, where

    u=[1,1,1,0,1,1,1,1,1,0,1].

The three constant C vertices' six core differences are {1,3,5,7,9,11}; their differences to d=5 are {2,6,8}. Their union is every r in [1,11] except {4,10}, exactly the low complement of those strips.

For each high C vertex, subtract 11k from its two core differences and its difference to d=5. The triples are, in their C order,

    {13,-7,8}, {22,20,17}, {21,19,18}, {12,10,11},
    {1,-1,2}, {9,7,14}, {6,4,15}, {5,3,16}.

Their union is {-7,-1} union [1,22], with every number once. These fill the two strip-complement holes 11k-7,11k-1 and then the whole interval [11k+1,11k+22]. Finally AB gives [11k+23,11k+44]. This proves the seed for every k>=2; positivity of the two negative-offset differences is ensured by k>=2.

Equivalently these are the exact finite identities of PROOFS_periodic_certificates.md with E=1,J=1. Both proofs are independent of the discovery parameter k=20.

## 3. Every even m and the layer reversal

In either seed B is a permutation of {0,2,...,2(n-1)}. If the current edge count is q, append two A labels q+2n and q+2n-1. Their 2n new differences are exactly [q+1,q+2n], while the old labels and differences remain valid. For m=2a+2 the full A formula is

    [q0,q0-1] union {q0+2nt-e:1<=t<=a,e=0,1},

where q0=n(k+4); every other layer retains the seed formula. This proves all even m with k>=2.

For k=1 use PROOFS_connected_one_outer.md. To cover even k and arbitrary m, construct the even-m formula with outer sizes exchanged and reverse (A,B,C,D) into (D,C,B,A), replacing each core index i by -i mod n. This is an explicit isomorphism, not a fresh existence claim.

## Code, verification and limits

odd_cycle_even_outer.py contains fixed seed constants and the construction. It does not depend on rediscovering a witness. verify_periodic_certificates.py checks the affine identities, compares both parameter conventions, deliberately rejects corrupted data, and verifies complete graphs over multiple outer parameters. Results are saved in results/periodic_certificate_verification.json.

For both-odd m,k>1 the module raises UnprovedCase. That means this formula family has not established the case; it is not a nongracefulness conclusion. The full arbitrary-core classification remains unproved.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
