# Square-lattice hard-core coexistence for $\lambda\ge 19/4$

**Xinglang Zhang** (Independent Researcher) and **Zhiqing Cui** (HKUST)\
16 December 2026 / Partial result for [Physics Commons PC-90027](https://openrsi.foundation/openrsi-physics/#commons/p/PC-90027)

**Theorem.** In the nearest-neighbor hard-core model on $\mathbb Z^2$,
at every common activity $\lambda\ge19/4$ there are at least two
infinite-volume Gibbs measures.

Thus any counterexample to upward closure of the coexistence set must
have **both** activities below $19/4$. We do not prove upward closure
there. Neither a critical value nor an assumption of translation
invariance is needed.

Blanca, Chen, Galvin, Randall and Tetali [1] prove coexistence for
$\lambda>5.3506$. Their sufficient condition
$\lambda>\mu_{\rm taxi}^4-1$ has right side greater than $4.8771$
([1], Theorems 1.1, 2.2 and 2.3). We build on their contour and
shift argument, but use two additional facts:

* The contour has no chord in the medial lattice. Its two sides
  are connected in the **original** lattice.
* The shifted configurations occupy certain prescribed sites beyond
  the contour. We count **distinct** sites, then bound the total
  weight of such images instead of bounding multiplicity pointwise.

The last step is a finite integer calculation. All geometric and
probabilistic details are given below.

## 1. Two events and a fixed shift

Write $\mathcal E,\mathcal O$ for the even and odd sublattices by
coordinate sum. Put $s=(1,0)$, $U_m=[-m,m]^2\cap\mathbb Z^2$,
$A=U_m\cap\mathcal O$ and $B=A+s$. Call a site *available* if
none of its four neighbors is occupied, regardless of its own occupation.
Let $F_A,F_B$ be the events that every site of $A,B$, respectively,
is available. Take $m\ge 12$.

For even $n>2m+4$, let $\nu_n$ be the hard-core distribution in
$D_n=\{z:\|z\|_1\le n\}$, with exterior exactly
$\mathcal E\setminus D_n$ occupied. Give an independent set $I$
weight $\lambda^{|I\cap D_n|}$. We prove, uniformly in these $n$,
$$
        \nu_n(F_A) \le \epsilon_m \nu_n(F_B),
        \qquad \epsilon_m\longrightarrow 0.                 \tag{1}
$$
Reflection $z\mapsto s-z$ interchanges $A$ and $B$. It gives the
reverse comparison for the reflected measures, with odd exterior.
Using translated test sets will let us use just the fixed shift $s$.

\newpage

## 2. A chordless polygon

For $I\in F_A$, take the union of all available odd sites and their
neighbors. This is contained in $D_n$: an odd site outside has an
occupied outward neighbor, and every odd site inside has all its
neighbors inside. Let $R$ be the component containing $U_m$ (which
is covered by the stars of $A$). Fill the finite complementary
components of $R$ to obtain $W$. Thus $W$ and $W^c$ are connected,
and $U_m\subseteq W\subseteq D_n$, since sites outside the diamond
can escape to infinity.

Every edge of the cut between the two sides has the form
$$
 u\in W\cap\mathcal E,\qquad v\in W^c\cap\mathcal O,
 \qquad u,v\notin I,\quad v\text{ not available}.            \tag{2}
$$
Indeed, the inside endpoint is in $R$, as a filled hole cannot
touch the infinite component. Odd sites of $R$ have all neighbors
in $R$; every even site of $R$ neighbors an available odd and is
empty. If $v$ were available it too would belong to $R$.
In particular **some exterior even neighbor of $v$ is occupied**,
since every neighbor in $W$ is a cut endpoint.

**Face rule.** A unit face meeting the cut has precisely two cut
edges, and they are perpendicular. The number is even. Four would
require both diagonals to have their ends connected, one through
$W$ and the other through $W^c$. Indeed a simple path on the
first side plus its diagonal is a Jordan curve. The other two
corners are off this curve, and the open segment joining them
crosses it transversely exactly once. Their path on the second
side would have to cross it too, which is impossible. Finally
opposite cut edges alone are impossible: their even endpoints
would be the two inside corners, forcing four cut edges.

Join the midpoints of those two cut edges in each such face. This
gives a disjoint union of simple polygonal cycles: degree two,
one segment on each side of a cut edge, no crossings. Each cycle
crosses the lattice edges at its own vertices and nowhere else.
By connectivity, all of $W^c$ lies outside it, and all of $W$ lies
inside it (start with the endpoints of one crossed edge). Thus
every cut edge crosses this cycle; there is only one cycle $\Gamma$
and it determines $W$.

Let $N$ be its number of segments, also the cut size. In the medial
square lattice two midpoints are adjacent when the corresponding
edges are perpendicular and incident. **Any** such pair on $\Gamma$
is joined in its common face, by the face rule. This proves
chordlessness. Also $N\ge4m$ from the horizontal span and the
horizontal increment $1/2$ in absolute value. In particular $N>40$.

\newpage

## 3. Forced sites and shared witnesses

Go clockwise and write one letter for each segment: $\mathtt I$ if
the two cut edges share their inside even endpoint, $\mathtt O$
if they share their outside odd endpoint. Consecutive $\mathtt I$'s
turn right (around the same inside site), consecutive $\mathtt O$'s
turn left; different letters continue straight. These are the two
choices in the next face. Neither letter occurs three times in
succession: that would put all four edges at a single site in the
cut, isolating it on its side. Count occurrences **cyclically**:
$$
 T=\#\mathtt{OO},\qquad P=\#\mathtt{OOIOO},\qquad
 Q=\#\mathtt{IIOOII}.
$$

An $\mathtt{OO}$ marks three consecutive cut edges around a single
exterior odd $v$. Conversely every exterior odd with three neighbors
in $W$ gives exactly one such turn by the face rule. Its fourth
neighbor $w$ is occupied by (2). Furthermore $w\in D_n$: an odd
$v$ outside the diamond has at most two neighbors inside; one
inside has radius at most $n-1$. This is why we chose the diamond.

**Counting lemma.** If $b$ is the number of distinct such $w$, then
$$
                      b\ \ge\ T-P-Q/2.                         \tag{3}
$$

Fix $w$ and mark its neighboring arms $v$ producing these turns.
Two perpendicular marked arms yield a substring $\mathtt{OOIOO}$:
their common neighbor other than $w$ is inside and the face at
$w$ joins the two arcs around that inside site. Distinct pairs
give distinct occurrences, since the turns specify the arms and
their unique witness. For $k$ marked arms, perpendicular pairs
cover the excess $k-1$ unless there are just two opposite arms.
(Four arms would in fact trap $w$ away from infinity.)

For this exception translate $w$ to $(0,0)$ and put the two arms
at $(\pm1,0)$. All four $(\pm1,\pm1)$ are inside. Both $(0,\pm1)$
are outside (no even outside vertex can be a cut endpoint by (2)),
and $(0,\pm2)$ are outside too,
or a third arm would be marked. At the edge from $(1,0)$ to $(1,1)$,
the arc around $(1,0)$ therefore continues around $(1,1)$ to
the edge to $(0,1)$ and then, still around $(1,1)$, to the edge
to $(1,2)$: in the latter face the opposite corner $(0,2)$ is
outside, so $(1,2)$ cannot be inside. The same holds below and
on the left. Thus **both** turns have $\mathtt{II}$ on each side.
Their two occurrences counted by $Q$ pay for the missing unit;
no turn belongs to two witnesses. This proves (3).

\newpage

## 4. Comparing weights before summing over polygons

Fix $\Gamma$. In any cardinal direction $d$, the number of cut
edges $(u,u-d)$ going out from $W$ is
$|W\cap\mathcal E|-|W\cap\mathcal O|$: every inside odd has its
neighbor in direction $d$ inside and even. Hence each count is $N/4$.
Put $H=\{u\in W:u-s\notin W\}$. For every source $I\in F_A$
having this contour use all the images
$$
 J=(I\cap W^c)\ \cup\ ((I\cap W)+s)\ \cup\ S,\qquad S\subseteq H .
$$

The translated part stays inside $W$ by (2), and no edge leaves it
for an occupied exterior site. It misses $H$. No $u\in H$ has an
occupied exterior neighbor. If $u$ had a translated neighbor $x+s$,
the occupied inside $x$ would neighbor $u-s\in W^c$, again impossible.
Since $H$ is even, all images are admissible. Also $B\subseteq W$;
the neighbors of each $a\in A$ are inside and empty before the
shift, so no translated point neighbors $a+s$. No exterior occupied
point can neighbor it either, by (2), and the additions are even.
Thus $J\in F_B$.

Given the contour, one recovers $S=J\cap H$ and undoes the shift.
The sum of image weights for each source is $(1+\lambda)^{N/4}$
times its weight. Every image still occupies the $b$ prescribed
exterior sites of Section 3, all in the random diamond. Under
$\nu_n$ conditioned on all odd occupations, evens in $D_n$ are
independent with parameter either $0$ or $p=\lambda/(1+\lambda)$.
The event $F_B$ is measurable on the odd sites. Consequently the
probability of $F_B$ **and** occupation of all $b$ sites is at most
$\nu_n(F_B)p^b$. We have not conditioned on the contour in this
last probability. By injectivity and (3),
$$
 \frac{\nu_n(F_A,\ \Gamma(I)=\Gamma)}{\nu_n(F_B)}
 \ \le\ (1+\lambda)^{-N/4}p^{T-P-Q/2}.                        \tag{4}
$$

The right side decreases for $\lambda\ge19/4$. Its logarithmic
derivative times $\lambda(1+\lambda)$ is
$-N\lambda/4+T-P-Q/2<0$, since $T\le N/2$.
This monotonicity of a bound on individual terms makes no assumption
on the set of activities with nonunique Gibbs measures.

Take $\lambda=19/4$ on the right. Upon cutting the cyclic word at
a root, we can use the linear counts of the three patterns at a
constant cost: at most four lost $P$'s and five lost $Q$'s, and a
lost $T$ can only help. A factor $(23/19)^7$ suffices.

\newpage

## 5. A finite contraction certificate

Normalize the medial lattice by a direct similarity to unit spacing
and put the first step east. Forbid $\mathtt{III},\mathtt{OOO}$
and any selected words of length 2 through 39 whose endpoint is
at unit distance from their start under the turn rule of Section 3.
They cannot occur: such a pair of vertices is nonconsecutive for
$N>40$ and would give a chord.

**Selection in** \texttt{check.cpp}. Extend binary words from the
origin, stopping at a repeated vertex, skipping triples, and
recording and stopping at the first visit to a neighbor of the origin
after step one. Discard branches at depth $j$ and Manhattan distance
$r$ if $j+r>40$, and stop by depth 39. The proof needs only validity,
not completeness, of this list. Including the two triples there are
755,508 exclusions.

Use a state for each prefix (including the empty string and full
words) of the exclusions and the three patterns of Section 3.
Append a letter and keep the longest suffix that is a state. Reject
if any excluded word ends there. On a surviving step let $\beta$
be the sum of $2,-2,-1$ for patterns $\mathtt{OO},\mathtt{OOIOO},
\mathtt{IIOOII}$ respectively ending there. In particular the first
two contributions cancel at an $\mathtt{OOIOO}$ ending.
The prefix rule works because deleting the last letter of a matching
suffix gives a previous matching prefix. All shorter suffix matches
are found by following longest proper suffix links, computed in
increasing depth. This accounts also for overlaps.

Let $M_{ij}$ be the sum, over surviving letters taking $i$ to $j$,
of $q_\beta=(4/23)^{1/4}(19/23)^{\beta/2}$. Products give precisely
the linear weights from (4). With $D=10^7$, replace $Dq_\beta$ by
its ceiling to obtain integer matrix $K\ge DM$ entrywise. In order
$\beta=-1,0,2$ the ceilings are
$$
        7\,105\,100,\qquad 6\,457\,777,\qquad 5\,334\,686 .
$$
They are verified by fourth powers. Start $x_i=10^9$ and calculate
$y_i=1+\lfloor(Kx)_i/D\rfloor$, replacing $x$ by $y$ until $y\le x$.
On comparison 83 the program separately checks all 5,238,271 rows:
$$
 1\le x_i\le 5\cdot10^{10},\qquad
 \min_i\{Dx_i-(Kx)_i\}=626\,669>0.                            \tag{5}
$$
The bounds on coordinates are checked throughout. Each row has at
most two terms, so the sum is at most $10^{18}$; fourth-power
comparisons are at most $10^{35}$ in unsigned 128-bit arithmetic.
No extrapolation of an eigenvalue or claim of convergence is used.

\newpage

## 6. Passage to Gibbs measures

By (5), $\rho=\max_i (Kx)_i/(Dx_i)<1$. Thus the sum of linear
weights over all accepted words of length $N$ starting at the
empty state $0$ is bounded by
$$
             (M^N\mathbf 1)_0\le (M^N x)_0\le x_0\rho^N .
$$
Every contour has a code consisting of a starting midpoint, first
heading and word. The turn rule reconstructs the entire walk.
As the polygon surrounds the origin and has perimeter $N/\sqrt2$,
its coordinate ranges contain zero and have length at most $N$.
There are at most $(4N+1)^2$ starting points in the half-grid and
four headings. Summing (4) therefore proves (1) with
$$
 \epsilon_m=4(23/19)^7 x_0
             \sum_{N\ge4m}(4N+1)^2\rho^N \ \longrightarrow\ 0.
$$
This argument needs no control of the small contours of a fixed
single-site test.

Fix $m$ so large that $\epsilon_m<1$. Take a weakly convergent
subsequence as $n\to\infty$, available by compactness of binary
configurations on a countable lattice. Its limit and the reflected
limit are supported on independent sets and are Gibbs measures.
Indeed, in a fixed finite region, the hard-core conditional
distribution depends only on the immediate exterior neighbors,
with positive normalizing denominator. Its identities against
exterior cylinder functions hold eventually and pass to the limit
by continuity; cylinders generate the exterior sigma field.

Both test events have positive probability under either limit:
emptying any finite set of $k$ sites has conditional probability
at least $(1+\lambda)^{-k}$ given its complement, and we may take
all the neighbors of $A$ and $B$. The inequalities (1) and its
reflection pass to the limits because these are cylinder events.
One measure gives strictly greater probability to $F_B$, the other
to $F_A$. This proves the theorem. $\square$

## Sources and credit

[1] A. Blanca, Y. Chen, D. Galvin, D. Randall and P. Tetali,
[Phase Coexistence for the Hard-Core Model on $\mathbb Z^2$](https://arxiv.org/pdf/1611.01115v2),
especially Sections 2–4. See also the
[problem statement](https://github.com/OpenRSI-Foundation/physics-commons/issues/645)
and R. Peled and Y. Spinka,
[Long-Range Order in Discrete Spin Systems](https://link.springer.com/article/10.1007/s00220-026-05778-z),
Section 3.1.1, for the open question.

Equal contributions (50% each): supervision and computational resources.
OpenAI Codex (gpt-6.3-astra xhigh) assisted with research, derivation,
code, verification and writing.
