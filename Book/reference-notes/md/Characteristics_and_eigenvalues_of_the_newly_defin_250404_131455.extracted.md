# Characteristics_and_eigenvalues_of_the_newly_defin_250404_131455.pdf

Source: C:\0Me\IUST\Graceful\Book\reference-notes\Characteristics_and_eigenvalues_of_the_newly_defin_250404_131455.pdf

Automatic text extraction; equations and figures require checking against PDF.

## Page 1

Phys. Scr. 100 (2025) 055201 https://doi.org/10.1088/1402-4896/adc3d2
PAPER
Characteristics and eigenvalues of the newly deﬁned Ala graph
Mehdi Alaeiyan
School of Mathematics and Computer Science, Iran University of Science and Technology, Narmak, Tehran 16846-13114, Iran
E-mail: alaeiyan@iust.ac.ir
Keywords: Ala graph, eigenvalue, quasi-λ-distance balanced;, bipartite graph
Abstract
Suppose G is a regular bipartite graph without isolated vertices. This paper introduces the bipartite Ala
graph Ala(m, G, k), where m  k are positive integers, and explores the properties of this family of
graphs, including Hamiltonian cycles and Eulerian characteristics. Additionally, we describe the
eigenvalues of the Ala graph and demonstrate thatAla(m, G, k) is vertex-transitive if and only if it is
isomorphic to the complement of the bipartite graphKn+1,n+1 with one factor removed.
1. Introduction
Graph theory is an essential branch of mathematics with numerous applications across various scientiﬁc and
practical ﬁelds [1–3]. Graph theory plays a pivotal role in artiﬁcial intelligence for tasks like network analysis,
pattern recognition, and machine learning algorithms[4, 5]. In data analytics, graphs are used to model
relationships and dependencies, facilitating data clustering and classiﬁcation [6]. In civil engineering,
graph theory helps in optimizing the design of structures, such as trafﬁc ﬂow, construction planning, and
structural integrity analysis[7]. Graph-based algorithms are fundamental in solving complex real-world
problems across multiple disciplines[8]. Kutnar et al [9] analyzes Hamiltonian compression in graphs,
particularly vertex-transitive graphs like Cayley graphs, and provides new results on Hamiltonian compression
for metacirculant graphs. Miraftabet al [10] discussed uniquely Hamiltonian vertex-transitive graphs, focusing
on those withﬁnitely many ends, and proves that each nonabelian free group has a Cayley graph with a unique
Hamiltonian cycle, which is also outerplanar. Glocket al [11] advanced the study of Hamiltonian cycles in dd-
regular graphs, proving a conjecture for sufﬁciently large dd and improving bounds on spectral conditions for
Hamiltonicity, with applications to random Cayley graphs and additive patterns in multiplicative subgroups.
Vilchis and Galeana[12] introduced the concept of dynamic HH-trails in HH-colored multigraphs, providing
necessary and sufﬁcient conditions for closed Euler dynamic HH-trails and polynomial-time algorithms to
transform cycles in an auxiliary graph into such trails. Bagheriet al [13] studied Hamiltonian cycles in plane
cubic graphs with a facial 2-factor, proving Hamiltonicity in the leapfrog extension of certain bipartite graphs
and providing partial solutions to Barnette’s Conjecture, extending beyond Goodey’s results.
Suppose Γ is an undirected graph that isﬁnite, simple, and connected. The vertices and edges ofΓ are
denoted by V(Γ) and E(Γ), respectively. For anyx ä V(Γ), the degreed(x) corresponds to the number of edges
incident with x.A n independent set refers to a set of vertices inΓ where no two vertices share the same edge. The
independence number α(Γ) of Γ is the size of the largest independent set inΓ. Additionally, avertex cover of Γ is a
set Q ⊆ V(Γ) that includes at least one endpoint of every edge. Thevertex covering numberof Γ, denoted byβ(Γ),
represents the minimum size of a vertex cover for the graph. Aone-factor of a graphΓ refers to a spanning
subgraph of Γ where each vertex has precisely one incident edge, making it 1-regular. Amatching in a graphΓ is a
set of non-loop edges with no shared endpoints. Theedge independent number ( )a¢G of Γ represents the size of
the maximum matching achievable within the graph. A setL of edges is anedge cover of Γ if every vertex ofΓ
incident at least one edge inL. The minimum size of an edge cover of graphΓ is denoted by ()b¢G .
Suppose S is a subset of vertex set ofΓ, V(Γ). If removingS from Γ makes it split into more than one
component, then S is a vertex cut of Γ. The connectivity of Γ, written κ(Γ), is the minimum size of a vertex setS
such that Γ − S is disconnected or has only one vertex. A positive integerk is the connectivity ofΓ if every vertex
cut of Γ has at leastk vertices. A graph with connectivityk is called k-connected.A disconnected setF of Γ is a subset
RECEIVED
2 December 2024
REVISED
12 February 2025
ACCEPTED FOR PUBLICATION
21 March 2025
PUBLISHED
1 April 2025
© 2025 IOP Publishing Ltd. All rights, including for text and data mining, AI training, and similar technologies, are reserved.

## Page 2

of its edgesE(Γ) that splits Γ into more than one component when removed. Theedge-connectivity of Γ, denoted
by ( )k¢G , is the size of the smallest disconnected set. A graph isk-edge-connected if every edge cover ofΓ has at
least k edges.
The graph Γ is classiﬁed as Eulerian if it possesses a closed trail that includes all of its edges. Additionally, it is
referred to as aHamiltonian graph if it has a closed path that visits every vertex in the graph once. This particular
cycle is known as theHamiltonian cycle. All the above concepts are drived from[14].
Let v and v¢ be any two vertices in the graphΓ. The shortest distance between them along the edges ofΓ is
( )dv v , ¢G . For two verticesv and v¢ that are connected by an edge inΓ,w ed eﬁne
{( ) ∣ ( )( ) }W zV d z v d z v ,, .vv, =ÎG < ¢¢G GG
When the graphΓ is clear from the context, we use the shorter notations ( )dv v, ¢ and Wvv, ¢. A graphΓ is
considered distance-balanced (DB) when, for every pair of adjacent vertices ()vv V, ¢Î G , the number of
elements in Wvv, ¢ is the same as the number of elements inWvv, ¢, denoted as∣ ∣∣ ∣WWvv vv,, =¢¢ . Furthermore, Γ is
said to be nicely distance-balanced(NDB) if there exists a positiveγΓ, such that for any arbitrary pair of adjacent
vertices v and v¢, the cardinality ofWvv, ¢ and Wvv, ¢ is equal toγΓ, i.e.,∣ ∣∣ ∣WWvv v v,, g==¢¢ G.It is worth noting
that a graph that is nicely distance-balanced(NDB) is also automatically distance-balanced(DB) due to the
speciﬁc condition placed onγΓ.
Consider an arbitrary edge vv¢ in the graphΓ. For any two integersi, j  0w ed eﬁne
() { ( ) ∣ ( ) () }Dvv z V d vz i d v z j,, a n d , .ji ¢= Î G = ¢ =
Ag r a p hΓ is said to be strongly distance-balanced (in short SDB) if ∣ () ∣ ∣() ∣Dv v D v v,,ii ii1 1¢= ¢- - ,h o l d sf o r
1  i  d and for every edge ()vv E¢Î G . We can observe that any graph that is SDB also satis ﬁes the
condition of being DB. For more comprehensive results and ﬁndings related to these graph types, see
[15–19].S u p p o s eλ is a positive rational number that is bigger than 1. A graph Γ has some sets Wvv, ¢ and Wvv,¢
for each edge vv¢ i ni t .I fo n eo ft h es e t sb ea l w a y sλ times the size of the other, then Γ is called a quasi- λ-
distance-balanced graph, or quasi- λ-DB for short [20].T h eA l ag r a p hA l a(m, G, k) was ﬁrst introduced by
Alaeiyan et al [20] as a quasi-λ-distance-balanced graph. For the ﬁrst time, the concept of the graph was
identiﬁed and analyzed in the study of quasi- λ-distance-balanced graph properties, with a focus on
applications to graph theory and molecular structures. The topological index derived from this graph has
proven to be a signiﬁcant tool, paving the way for its application in future research. Notably, these indices
hold promise for advancing the understanding and de velopment of chemical and physical systems. Imran
et al [21] calculated various topological indices, including the general Randic index, general sum
connectivity index, atom bond connectivity index, geometric arithmetic index, forgotten index, ﬁrst Zagreb
index, second Zagreb index, ﬁrst multiple Zagreb index, second multiple Zagreb index, and hyper Zagreb
index for different families of graphs. Let us de ﬁne the Ala graph, which serves as the central concept
of this paper.
Deﬁnition 1. Let t < n be positive integers. Consider at-regular bipartite graphG with 2n vertices, where the
vertex set ofG is partitioned into two subsetsB and C, each of sizen. Additionally, letm and k be integers such
that 1  m  k, and letA and D be sets of sizesm and k, respectively. The Ala graph Ala(m, G, k) is deﬁned as the
graph with the vertex setV = A ∪ B ∪ C ∪ D and the edge setE = E(G) ∪ {ab|a ä A, b ä B} ∪ {cd|c ä C, d ä D},
that is, E = E(G) ∪ E(Km,n) ∪ E(Kn,k).
An Ala graph Ala(m, G, k) is n − regular if m = k = n − t. The aim of this article is to investigate some more
characteristics of Ala graphs. For example, we examine the necessary and sufﬁcient condition for them to be
Eulerian and Hamiltonian, and we also demonstrate two other properties of this graph in the following
theorems.
Theorem 2. The Ala(m, G, k) is vertex-transitive iffm = k = 1 and G is an (n − 1)-regular graph.
We know thatt is an eigenvalue of thet-regular graph G ([22, Proposition 3.1]). The eigenvalue of the
adjacency matrix is one of the important tools in the Ala graph analysis, particularly in the calculation of the
graph energy. Akbariet al [23] derived the limits for the distribution of the Laplacian eigenvalues of a graphG.B y
using the properties of eigenvalues of the bipartite graphG and the adjacency matrix of the Ala graph, we can
characterize the eigenvalues of the Ala graph, in the next theorem.
2
Phys. Scr. 100 (2025) 055201 M Alaeiyan

## Page 3

Theorem 3. Let G be a non-emptyt-regular bipartite graph of order 2n and let Δ be the set of all eigenvalues ofG
except t, that is,Δ ={ θ | θ is an eigenvalue of G, andθ ≠ t}. Let μ be an eigenvalue of the Ala(m, G, k). Then
{} YY,, 012 Èm Î  D , where () ()Y m nk nt m nk nt m k n1 4222 2 2= ++ + ++ - and () ()Y m nk nt m nk nt m k n2 4222 2 2= ++ - ++ - .
2. Some properties of the Ala graph
Now we will describe some features of the Ala graph. As in deﬁnition 1, let V1 ≔ A ∪ C and V2 ≔ B ∪ D. Clearly,
V1 and V2 are two disjoint independent sets such thatV(Ala(m, G, k)) = V1 ∪ V2, and every edge of the Ala
graph connects a vertex fromV1 to V2. So Ala(m, G, k) is a bipartite graph.
In the following lemma, we state the sufﬁcient conditions that guarantee a bipartite graph has a Hamiltonian
cycle, which was proved by Amar[24].
Lemma 4. Let Γ be a balanced bipartite graph with 2n vertices that is connected. Ifu and v are any two vertices ofΓ
such that their distance is 3, then deg(u) + deg(v)  n + 1. Under this condition,Γ is Hamiltonian.
We will present the conditions that make the Ala graph Ala(m, G, k) have a Hamiltonian cycle.
Proposition 5. Suppose G is a non-empty bipartite graph that has 2n vertices and ist-regular. If 1 m = k  n − 1
and m  n − 2t + 1, then the Ala(m, G, k) is a Hamiltonian graph.
Proof. A spanning cycle switches between the two subsets of vertices that form the bipartite graph, so the Ala
(m, G, k) has a Hamiltonian cycle only ifk = m. It is easy to see that, the distance between every vertexa ä A and
d ä D is 3, and also for any pair of non-adjacent verticesb ä B and c ä C, we haved(b, c) = 3. Therefore by using
lemma 4,i f m  n − 1 and n  m + 2t − 1, then the Ala graph Ala(m, G, k) is Hamiltonian. ,
Theorem 6. Suppose G is a t − regular graph with edge set {∣ } E bc i j ,ii j n t=Î Î + . The Ala(m, G, k)i s
Hamiltonian iff m = k  n − 1 and t > 1.
Proof. Let Ala(m, G, k) be a Hamiltonian graph. We know thatm  k.I f S = A ∪ C, then by[14, Proposition
7.2.3], n + k  n + m.S o k  m. Therefore m = k.Now, assume thatS = B. Then m + 1  n. A Hamiltonian
cycle in Ala graph visitsm vertices of A and B alternately, so then − m remaining vertices ofB must visit n − m
vertices of C alternately. Hence it is required tot > 1.
Conversely, let {}A ai im 1= = , {}Bb i in 1= = , {}Cc i in 1= = , {}D di im 1= = and V(Ala(m, G, k)) = A ∪ B ∪ C ∪ D.
Then


(
)
baba a b c b c b b c d c d
cd c b a b
,,,, , , , , , , , , ,, , , ,
,, , ,, , ,
mm mm mm n n m m m
mn m
1 122 1 1 1 2 2 1 1
11 1 1
-+ + + + - -
-
is a Hamiltonian cycle. ,
Theorem 7. Ala(m, G, k) is an Eulerian graph iffn is even andm, k and t are even orn is even andm, k and t
are odd.
Proof. Suppose v is an arbitrary vertex of Ala(m, G, k). The degree ofv is n, m + t or k + t. It is known that a
connected graph is Eulerian iff its vertices all have even degree[14, Theorem 1.2.26]. Let Ala(m, G, k) be Eulerian,
then degree of each vertex of Ala(m, G, k) is even. Thenn, m + t and k + t must be even. It follows thatn is even
and m, k and t are even, or all three are odd. ,
Graph covering and matching are powerful techniques that can be applied to problems such as network
ﬂows, graph coloring and neural network design. So we characterize the covering and matching properties of the
Ala graphs in the following.
Proposition 8. (( ) ) { }mGk n km kAla , , max ,a =+ + .
Proof. Assume L be a maximum independent set in Ala(m, G, k). Suppose ﬁrst A LÇ¹ Æ . Since every vertex in
A is connected to every vertex inB by an edge, the setL has no elements in common withB. That is, L BÇ= Æ .
Hence A ⊆ L. Notice that there is an edge connecting every vertex fromC and D.S o C ⊆ L or D ⊆ L, which
implies L = A ∪ C or L = A ∪ D.Assume now, A LÇ= Æ . Then B ⊆ L and CLÇ= Æ . Therefore L = A ∪ D.S o
3
Phys. Scr. 100 (2025) 055201 M Alaeiyan

## Page 4

we can conclude thatα(Ala(m, G, k)) = max {m + n, m + k, n + k}.B yd eﬁnition of Ala graph,m  k, hence α
(Ala(m, G, k)) = max {m + k, n + k}. ,
Proposition 9. β(Ala(m, G, k)) = min{m + n,2 n}.
Proof. From [14, Lemma 3.1.21], we now thatα(Ala(m, G, k)) + β (Ala(m, G, k)) = m + 2n + k.
Assume α(Ala(m, G, k)) = m + k. Then m > n and we haveβ(Ala(m, G, k)) = 2n. Thus we can
conclude 2n < m + n.
Suppose now thatα(Ala(m, G, k)) = n + k. Then m < n and therefore m + n < 2n. Observe thatβ (Ala
(m, G, k)) = n + m. This completes the proof. ,
One of the most important facts about a bipartite connected graphΓ is () ( )abG= ¢ G [14, Corollary 3.1.24].
So by using[14, Theorem 3.1.22], we have the following result.
Corollary 10. (( ) ) mGkAla , ,b¢= max {n + k, m + k} and (( ) ) mGkAla , ,a¢ = min{m + n,2 n}.
Proposition 11. κ(Ala(m, G, k)) = min {n, m + t}.
Proof. Let S ⊆ V(Ala(m, G, k)), be a minimum vertex cut. It is easy to seeS Ú A ∪ D. It does not affect the
generality of the argument if we suppose thatS ⊆ B or S ⊆ A ∪ C.I f S ⊆ B, then since each vertex ofB is adjacent
to all vertices ofA, S = B. Let b ä B. It is not difﬁcult to see thatS = {x ä A ∪ C|xb ä E(Ala(m, G, k))} is a
minimum vertex cut inA ∪ C of size m + t. Hence κ(Ala(m, G, k)) = min {n, m + t}. ,
Now, from [14, Theorem 4.1.9], we can conclude the next proposition.
Proposition 12. (( ) ) mGkAla , ,k¢ = min {n, m + t}.
The graph Ala(m, G, k) has the property of being quasi-λ-DB iff k ≠ m and t is either n − k or n − m, and
nk
nml = ++ .I f k and m are equal andt is n − k or n − m, then Ala(m, G, k) has the property of being DB, as shown
in [20, Proposition 3.2]. Based on this, we can state the following proposition.
Proposition 13. The Ala graph Ala(m, G, k)i sa nNDB graph iff m = k = n − t. Moreover, in this case Ala(m, G, k)
is an n-regular graph.
Proof. Note that the Ala graph is a bipartite graph. So for any two adjacent verticesv and v¢, we have
(( ) )V mGk W WAla , , vv v v,, È= ¢¢ . Consider a and b in the setsA and B, respectively. Then it is obvious that:
∣ ∣∣ ∣Wn t W m t k2a n d .ab ba,, =- = + +
Similarly for any two adjacent vertexb ä B and c ä C, we have
∣ ∣∣ ∣Wm nWk n and .bc cb,, =+ = +
For every elementc of C and every elementd of D, we get:
∣ ∣∣ ∣Wk m tW n t and 2 .bd dc,, =+ + = -
Assume ﬁrst that Ala(m, G, k) is NDB. Since∣ ∣∣ ∣WWvv v v,, =¢¢ for each (( ) )vv E m G kAla , ,¢Î , we obtain
m = k = n − t. Thus the degree of each vertex isn. Hence γAla(m,G,k) = m + n.Conversely, let m = k = n − t. Then
Ala(m, G, k) is DB. As the Ala graph is bipartite, by[18, Lemma 3.2]Ala(m, G, k) is NDB. It is easy to see that in
this case Ala(m, G, k) is an n-regular graph. ,
Suppose v is a vertex in the graphΓ and i is an integer. We writeSi(v) for the set of all vertices ofΓ that have
distance i from v along the edges ofΓ. The graphΓ is strongly distance-balanced if, for every edgevv¢ of Γ and
every i between 0 and d, the number of elements inSi(v) and ()Svi ¢ is equal. This is shown in[17, Proposition
2.1]. We will present a proposition that tells us which Ala graphs are strongly distance-balanced.
Proposition 14. The Ala graph Ala(m, G, k)i s SDB iff m = k = 1 and t = n − 1.
Proof. By deﬁnition 1, we haveV(Ala(m, G, k)) = A ∪ B ∪ C ∪ D and E = E(G) ∪ {ab|a ä A, b ä B} ∪ {cd|
c ä C, d ä D}. Let us remark that the diameter of Ala(m, G, k) is 3. For any arbitrary vertexa ä A, b ä B, c ä C and
d ä D we have
4
Phys. Scr. 100 (2025) 055201 M Alaeiyan

## Page 5

|S0(a)| = |{a}| = |S0(d)| = |{d}| = |S0(b)| = |{b}| = |S0(c)| = |{c}| = 1,
|S1(a)| = |B| = n = |C| = |S1(d)|,
|S1(b)| = |A ∪ (S1(b) ∩ C)| = m + t, and |S1(c)| = |D ∪ (S1(c) ∩ B)| = k + t,
|S2(a)| = n and also |S2(d)| = n,
|S2(b)| = |(B⧹{b} ∪ D| = n − 1 + k,
|S2(c)| = |(C⧹{c}) ∪ A| = n − 1 + m,
|S3(a)| = |D| = k, |S3(d)| = |A| = m, and |S3(b)| = |S3(c)| = n − t.
Assume ﬁrst that Ala(m, G, k) is SDB. Thus∣ () ∣ ∣ ( ) ∣Sv Svii =¢ , for every edge (( ) )vv E m G kAla , ,¢Î and
i ä {0, 1, 2, 3}. From |S1(a)| = |S1(b)| and |S1(c)| = |S1(d)|, we conclude thatm = k. Also |S2(a)| = |S2(b)| implies
that k = 1 and so |S3(a)| = |S3(b)|, implies thatt = n − 1.Suppose now thatt = n − 1. Clearly, Ala(1, G,1 ) is SDB.
This completes the proof. ,
A graph Γ is vertex-transitive if any two vertices ofΓ can be interchanged by an automorphism. An
automorphism is a way to changeΓ into itself without changing its structure. The automorphism group Aut(Γ)
is the set of all possible automorphisms forΓ.W e ﬁnish this section with the proof of theorem2, which
characterizes the vertex-transitive Ala graphs.
The proof of theorem2.B y [17, Corollary 2.2], we know that every vertex-transitive graph isSDB.I n
addition, it is not difﬁcult to see that whent = n − 1, Ala(1, G,1 ) = Kn+1,n+1 − (n + 1)K2, the complete bipartite
graph Kn+1,n+1 minus a one-factor. By[25], Kn+1,n+1 − (n + 1)K2 is vertex-transitive and,
Aut ( () ) () Kn K S 1nn n1, 1 2 1 2-+ ´++ + . Therefore Ala(m, G, k) is SDB iff it is vertex-transitive. Hence by
proposition 14, the proof is complete. ,
3. Eigenvalues of the Ala graph
Eigenvalues of graphs are used in mathematics, physics, chemistry and computer science, etc. For example, the
largest eigenvalue is applied in information theory, epidemiology,ﬁnite dynamical systems, and geographic
studies. The minimum Hamming distance of a linear code in coding theory can be represented by the second
largest eigenvalue of a regular graph. There are more applications of eigenvalues of graphs. This section aims to
ﬁnd the eigenvalues of the Ala graph. For this purpose, we will use the following lemma.
Lemma 15. Suppose m, n, and p are any positive integers, andHn×m and Km×p are two matrices with the property
that the sum of the entries in every row of them isα and β respectively. Then the sum of the entries in every row ofHK
is αβ.
Proof. Suppose that H = [hij], K = [kjl] and HK = [gil]. Then for 1 i  n, we have

  

() () ( )
gg g h k h k h k
hk k k hk k k hk k
sh sh sh .
ii i p
j
n
ij j
j
n
ij j
j
n
ij jp
ip i p i n n n p
ii i m
12
1
1
1
2
1
11 1 1 2 1 2 2 1 2 2 2 1
12
åå å
ab
+++ = + ++
= + ++ + + ++ ++ ++
=+ + + =
== =
,
Let H be a non-singular matrix. ThenH−1H = I. Repeating the method of the proof of lemma15, we obtain:
Corollary 16. Let H be a non-singular squaren × n matrix. Assuming that each row ofH has a total ofα, then the
sum of the entries in every row ofH−1 is 1a .
According to the deﬁnition of the Ala graph, the adjacency matrix of the Ala graph is an
(m + 2n + k) × (m + 2n + k) matrix, which can be represented as a block matrix as follows.
≔( ( ) )AA m G k
J
JE
FJ
J
Ala , ,
00 0
00
00
00 0
,
mm mn mn mk
nm nn nn nk
nm nn nn nk
km kn kn kk
=
´´´´
´´ ´ ´
´´ ´ ´
´´ ´´
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
where Jl×h is a l × h matrix whose entries are all equal to 1, and 0l×h is a l × h matrix with 0 in every entry, for
positive integers l, h. It is easy to see that each row and each column ofEn×n and E FnnT n n=´ ´ has exactly t
entries equal to 1 and the rest of entries are 0.
5
Phys. Scr. 100 (2025) 055201 M Alaeiyan

## Page 6

Set E ≔ En×n and F ≔ Fn×n. The structure ofG is reﬂected in its adjacency matrix as follows.
≔( )B EF0 0 .1nn nn´ ´⎡⎣ ⎤⎦
We recall that, the eigenvalues ofB are real numbers which are symmetric with respect to 0(see [14, Lemma
8.6.8]). Note that eigenvalues ofEF are non-negative and the square root of these numbers are called singular
values of E. Let β1, K, βr,0 ,0 ,K,0 (r  n) be the n singular values ofE. Since EF has the same eigenvalues asFE,
and B EF FE00 nnnn2 = ´´⎡⎣ ⎤⎦, using the singular value decomposition forE, we see thatB2 has n eigenvalues
,,, 0 ,, 0r122bb¼¼ . Therefore, by the symmetry of spectrum ofB, the eigenvalues ofB are the 2n numbers
β1, K, βr,0 , K,0 , − β1, K, − βr. Furthermore, Let ZZ¢⎡⎣ ⎤⎦be an eigenvector ofG which is split into two parts
based on the bipartition ofG, and letβ be its corresponding eigenvalue. Then we have
()EZ Z FZ Z ,. 2bb¢= = ¢
We now turn our attention to prove the main result of the paper.
The proof of theorem3. Let A be the adjacency matrix of Ala(m, G, k).I f m > 1, then it is easy to see that 0 is
an eigenvalue ofA. Assume now thatμ is a non-zero eigenvalue ofA, and let [] j jmn k12cq= =++ be an eigenvector of
A corresponding to μ. Therefore, we obtain
()A .3cm c=
It follows thatθ1 = θ2 = L = θm and θ(m+2n+1) = θ(m+2n+2) = L = θ(m+2n+k). Let θi ≔ x ∀ i = 1, K, m, and
θm+2n+j ≔ s ∀ j = 1, K, k.Now, we can rewrite(3) as:
  ()
()
()
()
()
()
()
E
mx
mx
mx
,4
mn
mn
mn
m
m
mn
1
2
2
1
2
q
q
q
m
q
q
q
-=
-
-
-
++
++
+
+
+
+
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎤
⎦
⎥
⎥
and
  ()
()
()
()
()
()
()
F
ks
ks
ks
.5
m
m
mn
mn
mn
mn
1
2
1
2
2
q
q
q
m
q
q
q
-=
-
-
-
+
+
+
++
++
+
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
Multiplying []J 11 1n1 =¼´ from right by(4) we get:
   [ ][ ]
()
()
()
()
()
()
Em n x11 1 11 1 .
mn
mn
mn
m
m
mn
1
2
2
1
2
q
q
q
m
q
q
q
-= -
++
++
+
+
+
+
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
  [] ()
()
()
()
() () ()tm n x11 1 .
mn
mn
mn
mm m n
1
2
2
12
q
q
q
mq q q -+ + + = -
++
++
+
++ +
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
()tv u mnx ,6m- = -
where u ≔ θ(m+1) + θ(m+2) + L + θ(m+n) and v ≔ θ(m+n+1) + θ(m+n+2) + L + θ(m+2n).Repeating this method by
using (5), we obtain:
()tu v ksn .7m-= -
Thus sum of theﬁrst m equation in (3) gives us:
()ux ,8m=
and the sum of lastk equations in (3) gives us:
()vs .9m=
6
Phys. Scr. 100 (2025) 055201 M Alaeiyan

## Page 7

By taking (8) and (9) in (6) and (7) we obtain:
ts x m n x
tx s k s n
,
.
2
2
mm
mm
-= -
-= -
⎧
⎨⎩
Suppose that x ≠ 0. Then s ≠ 0 and so we have,
()t sx mn,1 02mm -= -
and,
()t sx kn sx .1 12mm-= -
From (10),
() ( )sxt mn1 .1 22m m=-
Set μ2 ≔ Y. By taking(12) in (11) we obtain:
()Y m nk nt Ym n k 0.22 2-+ ++ =
It follows that,
()Y m nk nt m nk nt m n k 42 ,1 22 2 2= ++ + ++ -
()Y m nk nt m nk nt m n k 42 .2 22 2 2= ++ - ++ -
So we have:
()YY YY,, ,. 1 31 1 2 1 3 2 4 2mm m m== - == -
Thus we obtained all the the eigenvalues of the Ala(m, G, k) with the assumption that both ofx and s are nonzero.
Now we canﬁnd the eigenvectors corresponding toμj, j = 1, 2, 3, 4.
From (4) and (5), we have,
 
()
()
()
()
()
()
()
()
EF I
mx tks
mx tks
mx tks
.1 4
m
m
mn
2
1
2m
q
q
q
m
m
m
-=
-+
-+
-+
+
+
+
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
Note that EF is independent ofm and k, while the obtained eigenvalues are dependent onm and k.S o
|EF − μ2I| ≠ 0 and (14) has a single unique solution as below:
 
()
()
()
()
()
()
()
EF I
mx tks
mx tks
mx tks
.
m
m
mn
1
2 21
q
q
q
m
m
m
m
=-
-+
-+
-+
+
+
+
-
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
Similarly, we conclude that
 
()
()
()
()
()
()
()
FE I
tmx k s
tmx k s
tmx k s
.
mn
mn
mn
1
2
2
21
q
q
q
m
mm
mm
mm
=-
-+
-+
-+
++
++
+
-
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
By corollary 16, the sum of the entries in every row of( )EF I 21m- - is t 122 m- . Therefore
≔≔ ( )() () () ( ) ( ) ( )yz ,. 1 5m m mn mn mn m n12 1 2 2qq q q q q== = = = =++ + + ++ + +
Thus, we have the following system of linear equations that has obtained by taking(15) in (3):
()
ny x
mx tz y
ty ks z
nz s
,
,
,
.
16
m
m
m
m
=
+=
+=
=
⎧
⎨
⎪
⎩⎪
Set x = n, from (13), we obtainy = μ. Therefore yi = μi, i = 1, 2, 3, 4. By pluggingnz = ys into the third equation
we get:
7
Phys. Scr. 100 (2025) 055201 M Alaeiyan

## Page 8

s nty
yn k
i, 1 ,2 ,3 ,4 ,i i
i
2= - =
and so
z ysn i, 1 ,2 ,3 ,4 .i i i==
Thus we obtain the eigenvector []i j jmn k12cq= =++ , corresponding to eigenvaluesμi, i = 1, 2, 3, 4. Suppose now
that x = 0, thus s = 0. If (EF − μ2I) is singular, then(14) implies that X = 0, which is impossible. Therefore
|EF − μ2I| = 0 and μ2 is an eigenvalue ofEF. On the other hand,μ is a singular value ofE.Suppose that G has f
components. Then each component ist − regular with adjacency matrixEi(1  i  f ). Hence
E = diag(E1, K, Ef). Since singular values ofE are just the singular values of eachEi, we can make the assumption
that G is a connected graph without losing any generality. From(3), we have
()0, 0, 17
i
n
mi
i
n
mni
11
ååqq ==
=
+
=
++
and
 
()
()
()
()
()
()
()
()
()
()
()
()
()
EF ,. 1 8
mn
mn
mn
m
m
mn
m
m
mn
mn
mn
mn
1
2
2
1
2
1
2
1
2
2
q
q
q
m
q
q
q
q
q
q
m
q
q
q
==
++
++
+
+
+
+
+
+
+
++
++
+
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
By (2), we conclude thatμ is an eigenvalue ofG. Since G is t − regular, t is an eigenvalue ofG with the
corresponding eigenvector v1 = [1, K,1 ]T. Hence
 
()
()
()
()
()
()
1
1
1
,
m
m
mn
mn
mn
mn
1
2
1
2
2
q
q
q
q
q
q
==
+
+
+
++
++
+
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎤
⎦
⎥
⎥
satisﬁes (18). However, it does not satisfy(17).S o μ ≠ t. As a consequence, we can take it as given thatG has an
eigenvalue ñ ≠ t, and that there is an eigenvector xy¢¢⎡⎣⎢ ⎤⎦⎥associated with ñ, where []xxx ,, n T1¢= ¢ ¼ ¢ and
[]yy y ,, n T1¢= ¢ ¼
¢
. It follows that Eyx¢= ¢ and Fxy¢= ¢ . Therefore
()EFx x FEy y ,. 1 922¢= ¢ ¢= ¢
Since the eigenvectors corresponding to distinct eigenvalues of the symmetric matricesEF and FE are
orthogonal, from (19) we have
·· ··E F xv xv F E yv yv ,.1 2 11 2 1¢=¢ ¢=¢ 
It implies that x 0
i
n
i
1
å ¢=
=
and y 0
i
n
i
1
å ¢=
=
.Therefore, when x = s = 0, every eigenvalue of the graphG, except t,
is an eigenvalue of Ala(m, G, k). ,
Figure 1. Ala(3, G,5 ).
8
Phys. Scr. 100 (2025) 055201 M Alaeiyan

## Page 9

To grasp the proof of theorem3,w e ﬁrst give an example of the Ala graph and compute its eigenvalues.
Example 17. Let n = 6, t = 4 and B EE0 0nnT nn= ´ ´⎡⎣⎢ ⎤⎦⎥be the adjacency matrix of bipartite graphG. The Ala
(3, G,5 ) shown in ﬁgure 1 has adjacency matrixA.
≔≔ ( ( ) )E AA G
J
JE
EJ
J
010111
110011
001111
111001
111100
101110
,A l a 3 , , 5
00 0
00
00
00 0
.T
33 36 36 35
63 66 65
63 66 65
53 56 56 55
=
´´ ´ ´
´´ ´
´´ ´
´´´ ´
⎡
⎣
⎢
⎢
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎥
⎥
⎡
⎣
⎢
⎢
⎢
⎢
⎤
⎦
⎥
⎥
⎥
⎥
It can be shown that the spectrum of Ala(3, G,5 ) is:
(( ) ) GSpec Ala 3, , 5 54 10 3 1 0 1 3 10 5411 2 2 8 2 2 1 1 .= --- -⎛⎝ ⎞⎠
4. Concluding remarks
This paper introduced the bipartite Ala graph, denoted as Ala(m, G, k), which is deﬁned for positive integers
m  k. The structure of this graph is based on at-regular bipartite graphG with additional sets and edges. The
study focused on exploring various structural properties of this graph family, such as its degree distribution, edge
connections, and the behavior of vertices in different subgraphs. In addition to these properties, the paper delved
into the spectral characteristics of the Ala graph by analyzing its eigenvalues. Eigenvalues provide important
insights into the graph’s structure, connectivity, and symmetry. Through this analysis, it was demonstrated that
the Ala graph is vertex-transitive, meaning that for any two vertices in the graph, there is a symmetry
(automorphism) of the graph that maps one vertex to the other. This vertex-transitivity holds if and only if the
Ala graph is isomorphic to the complement of the bipartite graphKn+1,n+1 (a complete bipartite graph) with one
factor removed, essentially removing certain edges while maintaining the overall structure of the bipartite
complement. This result highlights a deep connection between the Ala graph and well-known graph classes,
providing insights into how its symmetry and structural properties are tightly related to its eigenvalues. Future
work could explore extending Ala graphs to non-regular bipartite graphs, analyzing dynamic changes in their
structure, and applying their spectral properties to molecular modeling and network science. Additionally,
studying their algorithmic complexity and combinatorial aspects could provide deeper insights into their
theoretical and practical applications.
Acknowledgments
The author extends heartfelt gratitude to the Editor and the anonymous reviewers for their invaluable feedback
and constructive suggestions, which have signiﬁcantly enhanced the quality and clarity of this paper.
Data availability statement
The data cannot be made publicly available upon publication because no suitable repository exists for hosting
data in thisﬁeld of study. The data that support theﬁndings of this study are available upon reasonable request
from the authors.
Declaration of competing interest
The authors declare that there are no conﬂicts of interest.
ORCID iDs
Mehdi Alaeiyan https://orcid.org/0000-0003-2185-5967
References
[1] Boudersa M and Benseridi H 2023 Asymptotic analysis for the elasticity system with tresca and maximal monotone graph conditions
J. Math. Comput. Sci.29 252–63
9
Phys. Scr. 100 (2025) 055201 M Alaeiyan

## Page 10

[2] Al-Jarrah A, Massa’deh M O, Baareh A E K, Aljarrah M A, Alogla R M and Abu-Darwish N 2021 A study onr -edge regular intuitionistic
fuzzy graphs J. Math. Comput. Sci.23 279–88
[3] Sehgal A, Manjeet and Singh D 2021 Co-prime order graphs ofﬁnite abelian groups and dihedral groupsJ. Math. Comput. Sci.23
196–202
[4] Yan D, Tian Y and Cheng J 2017Systems for Big Graph Analytics(Springer International Publishing)
[5] Alaeiyan M, Alaeiyan M and Obayes K K 2024 Machine learning predicts graph properties: clique, girth, and independent numbers
Discrete Mathematics, Algorithms and Applications2450113
[6] Silva T C and Zhao L 2016Machine learning in complex networks(Springer)
[7] Kaveh A 2022 Introduction to graph theory and algebraic graph theoryTopological Transformations for Efﬁcient Structural Analysis
(Springer International Publishing)
[8] Kaveh A, Rahami H and Shojaei I 2020Swift Analysis of Civil Engineering Structures using Graph Theory Methods(Springer International
Publishing)
[9] Kutnar K, Marušič D and Razaﬁmahatratra A S 2024 Inﬁnite families of vertex-transitive graphs with prescribed hamilton compression
Annals of Combinatorics1–13
[10] Miraftab B and Morris D W 2025 On vertex-transitive graphs with a unique Hamiltonian cycleJ. Graph Theory108 65–99
[11] Glock S, Correia D M and Sudakov B 2024 Hamilton cycles in pseudorandom graphsAdvances in Mathematics458 109984
[12] Vilchis-Alfaro C and Galeana-Sánchez H 2024 Euler dynamic H-trails in edge-colored graphsAKCE International Journal of Graphs
and Combinatorics 21 48–56
[13] Bagheri Gh B, Feder T, Fleischner H and Subi C 2021 Hamiltonian cycles in planar cubic graphs with facial 2-factors, and a new partial
solution of Barnette’s Conjecture J. Graph Theory96 269–88
[14] West D B 2000Introduction to Graph Theory 2nd Edition(Prentice Hall)
[15] Balakrishnan K, Changat M, Peterin I,Špacapan S, Šparl P and Subhamathi A R 2009 Strongly distance-balanced graphs and
graph products Eur. J. Comb.30 1048–53
[16] Ilić A, Klavžar S and Milanović M 2010 On distance-balanced graphsEur. J. Comb.31 733–7
[17] Kutnar K, Malnič A, Marušič D and Miklavič Š 2006 Distance-balanced graphs: symmetry conditionsDiscrete Math. 306 1881–94
[18] Kutnar K and Miklavič Š 2014 Nicely distance-balanced graphsEur. J. Comb.39 57–67
[19] Miklavič Š and Šparl P 2012 On the connectivity of bipartite distance-balanced graphsEur. J. Comb.33 237–47
[20] Abedi A, Alaeiyan M, Hujdurović A and Kutnar K 2017 Quasi-λ -distance-balanced graphs Discrete Appl. Math.227 21–8
[21] Imran M, Farahani M R, Cancan M, Alaeiyan M and Akgül A 2024 On topological indices of certain families of graphsPhys. Scr. 100
015208
[22] Biggs N 1974Algebraic Graph Theory, 2nd Edition(Cambridge Mathematical Library Cambridge University Press)
[23] Akbari S, Alaeiyan M, Darougheh M and Trevisan V 2023 Classiﬁcation of trees by Laplacian eigenvalue distribution and edge covering
number Linear Algebr. Appl.677 221–36
[24] Amar D 1993 Applying a condition for a hamiltonian bipartite graph to be bipancyclicDiscrete Math. 111 19–25
[25] Marušič D 2003 On 2-arc-transitivity of Cayley graphsJ. Comb. TheoryB 87 162–96
10
Phys. Scr. 100 (2025) 055201 M Alaeiyan