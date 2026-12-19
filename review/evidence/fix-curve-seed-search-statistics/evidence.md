# Recorded evidence — Correct curve-seed search counts and sieve density estimates

Question: Should the seed-search reports and the prime-order density and sieve estimates use the correct counting conventions and elliptic-curve divisibility laws?

## FND-104318 — Two P-521 seed reports compare extra hits with expected totals

- Severity: **informational** · Reviews: 3
- Full record: [FND-104318](https://shrincs.review/findings/FND-104318/)

One report predicts 0.693 extra hits in a window that already contains its only possible hit. Another compares 14 alternatives with a mean for all hits, including the reference. Keeping the reference fixed gives exactly zero and 14 extras in the two windows.

### What is happening

This concerns two P-521 research reports outside SHRINCS itself. Both means count all hits in a randomly placed window. The observations leave out the known hit. Once its position is fixed, the regular spacing determines exactly how many more hits fit.

### Why it matters

In the first window, a second hit cannot fit. In the second, 15 hits fit, including the known one. Changing the start of the second window at random can give 15 or 16 hits in total. It can never give 14 in total. The observed 14 alternatives agree exactly with the fixed position.

## FND-104661 — P-224 candidate 94 gives no curve to count

- Severity: **informational** · Reviews: 3
- Full record: [FND-104661](https://shrincs.review/findings/FND-104661/)

A follow-up groups candidates 94 and 139 as having composite orders. Candidate 94 fails before a curve exists. Candidate 139 gives a curve of even order. The cited study leaves the skipped indices open. The distinction changes which rows belong in a cofactor census.

### What is happening

This is a reporting error in a P-224 study outside SHRINCS itself. The earlier replay asks which candidates had prime order and leaves the numbers open. The later study correctly says in its main text that candidate 94 gives no curve. Its follow-up assigns that candidate a point count anyway.

### Why it matters

When counting curves with a small cofactor, classifying both rows as composite would add an extra row to the set of curves to test. Candidate 94 has no point count to divide. Candidate 139 does, and its count is even. Moving the row number by one in either direction still gives no curve near 94.

## FND-105103 — Five earlier seed blocks share the first byte of block 1135

- Severity: **informational** · Reviews: 2
- Full record: [FND-105103](https://shrincs.review/findings/FND-105103/)

The seed reproduction gives one earlier block with the same first byte as block 1135. Five earlier blocks share it. The longest shared prefix remains one byte.

### What is happening

This discrepancy is in the seed reproduction. Five earlier blocks share the first byte. Block 1135 begins with d0 followed by 9e. Each of the five earlier blocks that begins with d0 has a different second byte from block 1135.

### Why it matters

A reader comparing how often a seed prefix recurs before and after the published seed would start with one earlier match when there are five.

## FND-105327 — Prime-order candidate note assumes 2/3-torsion cancels: GL_2 gives 612.59*K, not 361.13*K

- Severity: **informational** · Reviews: 3
- Full record: [FND-105327](https://shrincs.review/findings/FND-105327/)

GRV-070097 claims P(odd #E)=1/2 and P(3 not| #E)=2/3 cancel parity/3-torsion factors, yielding 361.13*K Euler-valid curves (722.26*K raw). Exact GL_2(F_l) Frobenius-trace distributions over p=2^521-1 give c_2=2/3, c_3=15/16, and C_p=0.589514, requiring 612.59*K curves (1.696x more).

### What is happening

This discrepancy is in the analysis note itself, not in SHRINCS, P-521, or the node code (`src/crypto/p521.cpp`, lines 94–112). Elliptic-curve group orders do not obey uniform random-integer divisibility: Frobenius traces follow the determinant-`p` coset of `GL_2(F_l)`. At `l = 2`, only `2` of `6` matrices have odd trace, so odd-order probability is `1/3` (a `2/3` correction factor, not `1`). At `l = 3` (`p = 1 mod 3`), `15` of `24` matrices avoid `3`-torsion, giving `5/8` (a `15/16` factor, not `1`). Combining all primes gives `C_p = 0.589514` and density `1 / 612.59` per Euler-valid curve (`1 / 1225.18` per raw seed), so the note undercounts candidates by `1.696x`.

### Why it matters

The error understates candidate-search budgets by nearly 70% in that archived note. Neither P-521 nor Bitcoin verification is affected.

## FND-105980 — Small-prime q<=257 elliptic-curve survival is 0.059 (17x), not 0.100

- Severity: **informational** · Reviews: 3
- Full record: [FND-105980](https://shrincs.review/findings/FND-105980/)

GRV-070519 uses the random-integer survival product(1-1/q)=0.099963 to claim at most ~10x candidate reduction for q<=257. Under the elliptic-curve divisibility law over F_{2^521-1}, P(q|#E) is q/(q^2-1) when p=1 mod q and 1/(q-1) otherwise, giving survival 0.058964 (~16.96x).

### What is happening

Elliptic-curve group orders are divisible by small primes more often than random integers. Counting determinant-p Frobenius matrices modulo q gives probability q/(q^2 - 1) when p is 1 modulo q (including 2/3 at q = 2, 3/8 at q = 3, 5/24 at q = 5) and 1/(q - 1) otherwise. Across all 55 primes up to 257, the modeled expected survival is 0.058964 (16.96x modeled reduction). The random-integer heuristic understates modeled candidate reduction, and its claimed "at most ~10x" upper bound is unsupported.

### Why it matters

The missing wall-clock benchmark conclusion remains true, and no P-521 parameter or Bitcoin consensus rule is affected. However, the random-integer heuristic misstates both modeled survival (0.099963 vs 0.058964) and bound direction ("at most ~10x" vs ~17x modeled reduction).

## FND-106278 — Sieve survival at L=100 uses random-integer 1/l instead of EC GL_2 law

- Severity: **informational** · Reviews: 3
- Full record: [FND-106278](https://shrincs.review/findings/FND-106278/)

GRV-070626 models L=100 sieve survival with random-integer 1/l (0.2406 single / 0.0383 pair) and omits l=2 (asking to confirm 2 adds nothing). Under the GL_2(F_l) elliptic-curve law over F_{2^521-1}, odd-prime expectations are 0.2132 (4.69x) / 0.0251 (39.87x), and l=2 multiplies both by 1/3.

### What is happening

Small primes divide elliptic-curve orders more often than random integers. Under the Frobenius matrix model, divisibility probability is l/(l^2 - 1) when p is 1 modulo l and 1/(l - 1) otherwise — above 1/l for every prime. Across odd primes 3..97, modeled survival is 0.2132 (4.69x, ~1,535/7,201) single and 0.0251 (39.87x, ~181/7,201) pair. At l = 2, orders are even with probability 2/3 and curve and twist share parity, so l = 2 multiplies both modeled survivals by 1/3 (0.0711 / 14.07x single; 0.0084 / 119.62x pair).

### Why it matters

No P-521 parameter or consensus rule is affected. However, the random-integer heuristic understates modeled sieve reduction and misstates l = 2; exact window counts still require an empirical census.
