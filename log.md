# PC-90027 (square-lattice hard-core gas), 2026-12-16 UTC

07:13–07:15. Read proposal #645, Founding metadata, all-state
search and site contributions. Only the proposal and a cross-link
from #1240 (high dimension), no solution found. Question concerns
all infinite-volume Gibbs measures, not only invariant ones.
Checked Peled–Spinka §3.1.1 in the Springer PDF: still open there;
§3.1.2 discusses uniqueness with unequal sublattice activities in
dimension two. Sinclair et al. arXiv:1410.2595 gives uniqueness
below 2.538; Blanca et al. arXiv:1611.01115 gives coexistence
above 5.3506. Read Theorem 1 of Eriksson ARR-2026-5JPRDT07FR81ETEV
reporting SSM through 2.580; no independent audit yet, do not rely
on that improvement. Häggström DOI 10.1214/ECP.v7-1048: OpenAlex
abstract only, listing other periodic examples with and without
monotonicity; the apparent PDF from Project Euclid is HTML.
Primary sources in .research/square plus .research/cube/1410.2595.txt.

Next: test comparison arguments for the parity extremal states.
Increasing the common activity acts in opposite directions in the
staggered order on the two sublattices. Plain FKG does not itself
give the desired comparison. Check any finite identity on boxes
before passing to Gibbs limits.

07:15–07:20. Read van den Berg–Steif (1994), especially (2.6),
Lemma 3.2 and Prop. 3.3. A disagreement cluster can be switched,
but its weight includes a residual partition function, so common-
activity monotonicity is not immediate. Investigate sharper control
of the possible re-entry window. In Blanca et al. §§2–4, for a
given contour the shifted image must still contain every EXTERIOR
even site uniquely witnessing an exterior blocked odd site.
This costs an extra factor p per distinct witness, missed by a
pointwise multiplicity bound. Exterior turns require witnesses;
two adjacent arms at one witness force successive turns at distance
three, and opposite arms without neighboring arms force gaps two on
both sides. Need account for these collisions and the boundary.

07:20–07:21. Use I/O for a contour segment around the inside
even/outside odd endpoint. Repeating the letter turns. Initial
prototype missed a forbidden word when it was a proper suffix
of the new state; the growth exceeding the golden ratio exposed
that failure. Corrected by testing all suffixes. With closed
subwalks forbidden through 28, preliminary weighted growth 1.56343
near lambda=4.875. Try also charging IOIOIOI: the central O must
have one of two outside even neighbors occupied, neither already
forced. Finner exponent 1/4 or direct repeated Hölder.

07:21–07:28. Floating trials with no returns through length 40,
then 44: at 4.875 the estimated fourth powers minus one are
4.89443 and 4.87660 (4.88740 and 4.86959 if including the extra
seven-letter charge). Do NOT count deterministic exterior sites as
Bernoulli trials. Use even-radius diamonds for even boundary, so
an exterior odd with three neighbors inside has its fourth neighbor
in the random region too. Drop the seven-letter charge altogether.
Every direction exposes exactly the even-minus-odd cardinality;
use two translated test sets and opposite shifts.

New restriction: filling holes gives two connected sides. Alternation
on a unit face is then impossible; thus even a chord of the medial
cycle is impossible. Replace the first-return search by a first
near-return search (near.cpp). At 4.75 through length 39, floating
estimate for the fourth power minus one 4.7498832404. Also tried
banning the two opposite edges of a face explicitly; dispensable.
Target 19/4, with only two collision rebates and the chord rule.
Next: positive integer vector and direct geometry checks.

07:28–07:31. g++ -std=c++17 -O3 -Wall -Wextra -Wconversion check.cpp
-o check. The fourth-power ceiling test uses D=10^7 to keep
all products in 128 bits. ./check: strict at iteration 83, slack
626669. ./check --damage sets the root coordinate to one: rejected.
Separate g++ build of audit.cpp: signed heading via popcounts
and packed-word direct lookup verify every exclusion, transition
and charge. Python Fraction fourth powers and geometry.py: of 37198
connected examples (including two separate arches), the adjacent
correction is needed on 5835 and the opposite correction on one.
The opposite example deliberately leaves (0,2) exterior and connects
the two sides by a long arch. Finite tests are not the contour proof.

07:32–07:35. Wrote out all steps. No need to assume the checkerboard
limits characterize uniqueness: the two reflected measures already
give different probabilities. Rechecked boundary equality W=D_n and
explicitly included S=H. Compiled with Pandoc (replaced a missing font
glyph); reread the PDF by pdftotext -layout. python3 -ISB shift.py:
for a smaller test on a translated diamond, enumerated all 139344
independent sets by even set and available odds; all 39184 source
images with maximal additions are admissible and invertible, and the
exact pre-rebate mass bound holds on every one of 161 contours.
Recompiled final check.cpp after the explicit failure return needed
for inclusion from audit.cpp; same vector certificate. Rechecked
Theorems 2.2–2.3 in [1], Peled–Spinka §3.1.1 and proposal #645.
No site solution in a new contributions query; #1240 cross-references
this problem but asks about high dimensions.

Scope: this controls all sufficiently high activities uniformly, not
the comparison in the remaining interval. Only the integer check is
used to prove the finite estimate; the other diagnostics would not
alone justify any infinite-volume assertion.
