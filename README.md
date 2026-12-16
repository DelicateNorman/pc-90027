# Square-lattice hard-core coexistence for λ ≥ 19/4

**Xinglang Zhang** (Independent Researcher) and **Zhiqing Cui** (HKUST).\
Equal contributions (50% each): supervision and computational resources.
OpenAI Codex (gpt-6.3-astra xhigh) assisted with research, derivation,
programming, verification and writing.

[Proof, six pages](proof.pdf) · [Source](proof.md) · [Work log](log.md) ·
[Checks](check_output.txt) · [Research record](trace/actions.jsonl)

Partial result for [PC-90027](https://openrsi.foundation/openrsi-physics/#commons/p/PC-90027)
([proposal #645](https://github.com/OpenRSI-Foundation/physics-commons/issues/645)).
We prove that every pair that violates upward closure of the coexistence
set must have both activities below 4.75. The question there is open.
The proof bounds the weight of contours in two dimensions, using
chordlessness and the cost of distinct forced exterior occupations.
It is uniform in the volume, and takes weak limits only after fixing
a finite event that separates the two boundary conditions.

## Reproducing the calculation

There is no official checking program. To verify the only computer
lemma, use a 64-bit Linux machine (tested with GCC 13.3 and C++17,
unsigned 128-bit integers). Run from this directory:

```sh
g++ -std=c++17 -O3 -Wall -Wextra check.cpp -o check
./check
```

About 11 seconds and 224 MiB here. The program constructs the finite
matrix and its positive integer witness from scratch and checks (5),
with minimum slack **626669**. No input file or floating point.
Inspect Sections 2–5 for the geometric encoding and weight comparison.
Additional diagnostics (roughly two minutes total, Python 3.12 standard library):

```sh
g++ -std=c++17 -O3 -Wall -Wextra audit.cpp -o audit
./audit
python3 -ISB geometry.py
python3 -ISB shift.py
```

- The audit reuses the constructed trie. It independently checks every
  prohibited displacement by heading counts, every target by direct
  packed-string suffix search, and every charge and rejection flag.
- The geometry check constructs filled shapes from actual lattice sites,
  including explicit opposite and triple collisions. The shift test
  sums exact weights of all independent sets on a small diamond.
- Negative control: `./check --damage` must exit 1 with
  `FAIL: no strict contraction` after changing the root entry.

## Sources and record

- Blanca, Chen, Galvin, Randall and Tetali,
  [arXiv:1611.01115v2](https://arxiv.org/pdf/1611.01115v2),
  Theorems 1.1, 2.2, 2.3 and Sections 3–4 (baseline and method).
- Peled and Spinka, [Section 3.1.1](https://link.springer.com/article/10.1007/s00220-026-05778-z)
  (open question), and the proposal linked above.

The timestamped JSONL is a redacted export of research tool calls and
outputs, including unsuccessful approaches. Some entries are excerpts
of mixed calls or long outputs. Private data, unrelated work and
administrative activity are omitted. The log explains the transition
from numerical exploration to the rigorous proof. The final code and
paper here supersede intermediate versions visible in the record.
