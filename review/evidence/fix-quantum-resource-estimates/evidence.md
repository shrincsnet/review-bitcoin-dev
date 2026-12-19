# Recorded evidence — Correct quantum-attack resource estimates for P-521

Question: Should the quantum resource estimates (RNS modulus count, qubit-cap window model, Draper QFT T-count, Ekera-Hastad scaling) be replaced with the figures from their cited sources?

## FND-087421 — Small-headroom RNS table understates the Chevignard P-521 modulus count by over 5,000x

- Severity: **informational** · Reviews: 3
- Full record: [FND-087421](https://shrincs.review/findings/FND-087421/)

GRV-057087 answers TASK-081485 on the Chevignard 1,895-qubit P-521 RNS circuit using k<=8 headroom (33 moduli at w=16, 17 at w=32) and concludes no unique count exists. ePrint 2026/280 Lemma 6 fixes M > 2^2,939,648 (k = 2,939,127), requiring 183,728 16-bit slots (~150,562 16-21-bit primes).

### What is happening

The referenced EUROCRYPT 2026 construction (Chevignard, Fouque, and Schrottenloher, IACR ePrint 2026/280) does not leave headroom unspecified and does not use iterative Montgomery RNS reduction with small `k`. Its Lemma 6 fixes the integer-lifted projective binary-tree coordinate bound for P-521 (`n = 521, m = 36, kappa = 6`) at `B = 1,469,824` bits, requiring `t = 2B = 2,939,648` bits and `M > 2^2,939,648` (`k = 2,939,127` bits above `p`). Plugging that actual headroom into the record's own formula `ceil((521 + k) / w)` yields `183,728` at width 16 (`91,864` at width 32), not `33` (`17`), and the paper uses roughly `150,562` primes of 16 to 21 bits (`151,621` primes starting from 2).

### Why it matters

No defect in pinned P-521 parameters or node code is claimed. The discrepancy matters because the record understates the referenced circuit's RNS modulus count by more than three orders of magnitude (`5,567x` at `w = 16`) and wrongly frames the scheme as lacking a defined dynamic-range bound.

## FND-106391 — Qubit-cap window flip 0->7 rests on invented 2^w model, not Haner 2020

- Severity: **informational** · Reviews: 3
- Full record: [FND-106391](https://shrincs.review/findings/FND-106391/)

GRV-070935 claims a 4,719-qubit cap forces w_a=w_m=0 and a 4,300 cap forces switching to 1,895-qubit compressed Shor with w*=7 via a toy Q0+2^w model. In Haner et al. 2020 (GRV-064653), Low-W P-521 uses 4,258 qubits with w_a=22 (in-place QROM adds +w_a, not +2^w), fitting both caps.

### What is happening

Both feasibility conclusions are artifacts of an invented `Q0 + 2^w` toy model rather than Haner et al. (2020). In Haner's actual in-place QROM circuit, exponential table size affects T-count while spare inversion ancillas are reused for a net width cost of only `+w_a` qubits, not `+2^w`. Haner's Low-W P-521 circuit requires 4,258 logical qubits with `w_a = 22`, which fits under both the 4,719 cap (461 qubits of slack) and the 4,300 cap (42 qubits of slack) without forcing zero windowing or switching to the 1,895-qubit circuit.

### Why it matters

No P-521 parameter or Bitcoin consensus rule is affected. However, the record does not answer the Haner windowing question and states false feasibility barriers at both qubit caps.

## FND-106505 — Draper QFT T-count omits rotation multiplicity, QFT/iQFT, and modular layers; 37-56x is off by 1000x+

- Severity: **informational** · Reviews: 3
- Full record: [FND-106505](https://shrincs.review/findings/FND-106505/)

A prior null-result note on P-521 prices exact Draper QFT addition at 407,161 T (37-56x EAC) by summing 3k once without multiplicity or QFT/iQFT/modular layers. Under its own 3k model, bare 521-bit Draper takes 213.3M T and 522-bit modular Beauregard takes 643.7M T (58,836x-88,253x EAC).

### What is happening

This discrepancy concerns that prior review note on quantum circuit costs for 521-bit Mersenne arithmetic, not `doc/p2mr-pqc.md` (lines 167-178) or `src/crypto/p521.cpp` (lines 94-112). First, even `sum_{k=1}^{521} 3k` is `407,943`, not `407,161` (`3 * 521^2 / 2 = 407,161.5`). Second, in a width-`w` QFT or `PhiADD` layer, rotation `CR_k` occurs `w - k + 1` times rather than once, so a single 521-bit layer already costs `71,114,940 T` under the note's own `3k` pricing (`+ 3 T` per `CS`). Third, standalone Draper needs 3 layers (`QFT + PhiADD + iQFT`, `213,344,820 T`) and modular Beauregard addition needs 9 layers at 522 bits (`643,719,987 T`), making the ratio `58,836x-88,253x` (or `102,962x-154,443x` against Gidney's `4 T`/Toffoli `4,168-6,252 T`), not `37-56x`.

### Why it matters

Omitting per-angle multiplicities, forward/inverse QFTs, and modular layers understates exact QFT modular addition cost and the EAC advantage by over three orders of magnitude. The qualitative conclusion that Toffoli EAC is cheaper still holds.

## FND-106306 — Ekera-Hastad depth scaling misstated as D/s with dim-s lattices and 96 classical ops

- Severity: **informational** · Reviews: 2
- Full record: [FND-106306](https://shrincs.review/findings/FND-106306/)

GRV-070787 states that Ekera-Hastad parameter s yields s runs of depth D/s (4x reduction, same total depth), s separate dim-s lattices, and s*(s!)=96 ops at s=4. In fact per-run additions are m+pad+ceil(m/s) (652 vs 1,042 = 1.598x on P-521, 2.503x total) with one (n_runs+1)-dim lattice.

### What is happening

This finding is about a merged research note rather than SHRINCS or deployed P-521 code. All four scaling claims are wrong. In Ekera (2019) and Ekera-Hastad (2017), per-run additions scale as m + pad + ceil(m/s), not D/s: on P-521, s = 4 cuts additions from 1,042 to 652 (1.60x reduction, not 4x), while four runs raise total additions 2.50x to 2,608. Post-processing combines all runs into one (n_runs + 1)-dimensional lattice (dimension 5 or 6), not four dimension-4 lattices, and LLL plus Babai on 521-bit vectors is not 96 operations.

### Why it matters

SHRINCS and deployed P-521 code are unaffected, and classical post-processing at s = 4 stays cheap next to a quantum run. However, the note overstates the per-run depth speedup by over 2.5x and misrepresents total quantum cost and lattice structure.
