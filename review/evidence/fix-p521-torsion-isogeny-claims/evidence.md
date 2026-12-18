# Recorded evidence — Correct torsion, isogeny and point-counting claims for P-521 candidate curves

Question: Should the torsion, volcano, SEA and twist-pairing statements in the P-521 section be replaced with the independently verified results?

## FND-099700 — An x-only eleven-division gcd does not prove eleven divides the negative-sign order

- Severity: **informational** · Reviews: 2
- Full record: [FND-099700](https://shrincs.review/findings/FND-099700/)

Question asked which negative-sign curves in S_240..S_359 fail primality because 11 divides the order. Write-up lists twelve degree-five x-only gcds as 11|n_neg, including S_272. Independent: gcd deg 5 MATCH, all five Legendre -1, so 11 does not divide n_neg.

### What is happening

This is not about the hash-based signature scheme. Independent field arithmetic on the published negative coefficient of one listed seed reproduces the degree-five gcd and finds no two-torsion. All five field x-coordinates have quadratic character minus one on the curve cubic, so y lies outside the prime field. Eleven does not divide twice the field prime plus two, so it divides exactly one of the curve order and the opposite-sign order. The x-only gcd therefore does not prove eleven divides the negative-sign order. A prior census listed that seed as surviving two-through-thirteen torsion, with smallest prime factor seventeen.

### Why it matters

A reader who takes a degree-five x-only gcd as eleven dividing the negative-sign order will mark a curve composite for the wrong prime and miss that the listed seed's order is already recorded with smallest prime factor seventeen. Named curve bytes are unchanged. The seed stream was not rerun.

## FND-099980 — The thirteen-index 7-torsion twist list includes seeds with no 7-torsion

- Severity: **informational** · Reviews: 3
- Full record: [FND-099980](https://shrincs.review/findings/FND-099980/)

Question asked which E(-b_k) in S_240..S_299 have an F_p point of order 7. Write-up lists 13 indices. Independent: n_neg(S_249)%7=3; psi_7 gcd on published -b_248 and -b_249 is degree 0. Six listed indices are published NQR. Control on named curve MATCH. No srand48. No SHA-1. No SEA.

### What is happening

This is not about the hash-based signature scheme. Independent integer arithmetic on a published twist order in that thirteen-index list is three modulo seven, so seven does not divide it. The seventh division polynomial on the published negative coefficient at another listed index has no field roots, so that twist has no field point of order seven. Six further listed indices are already recorded as having no coefficient in the field. The same test on the named curve matches the published residue of the order and of the twist order modulo seven.

### Why it matters

A reader who treats those thirteen indices as the complete seven-torsion census of the window is reading a list that includes seeds with no curve and at least two Euler-valid twists whose orders are not divisible by seven. Named curve bytes are unchanged.

## FND-100438 — The height-1 5-volcano rate among prime-order curves is 1/20, not 1/15

- Severity: **informational** · Reviews: 3
- Full record: [FND-100438](https://shrincs.review/findings/FND-100438/)

Question asked the fraction of 1000 prime-order neighbors with volcano height at least one versus the named curve's height-zero five-volcano. Write-up reports unconditioned 1/15 at five and no sample. Independent: valuations MATCH; prime-conditioned uniform rate at five is 1/20. No SEA.

### What is happening

This is not about the hash-based signature scheme. The question asked what fraction of at least one thousand neighboring prime-order curves have volcano height at least one at three, five, or seven, compared with the named curve's flat height-zero five-volcano. Independent arithmetic confirms the named valuations and the seven-is-impossible law. For a residue prime with the field prime congruent to one, the uniform rate of height at least one among curves whose order avoids that prime is one over q times q minus one. At five that is one twentieth, not one fifteenth. The thousand-curve sample was not taken.

### Why it matters

A reader who takes fourteen-fifteenths height-zero as the asked prime-order centre at five will use the wrong binomial rate, six and two-thirds percent in place of five percent. Named curve bytes are unchanged. The seed stream was not rerun.

## FND-100677 — The 5-mod-8 test used the cubic discriminant, not t-squared minus four-p

- Severity: **informational** · Reviews: 2
- Full record: [FND-100677](https://shrincs.review/findings/FND-100677/)

Question asked whether D five modulo eight on t-squared minus four-p rules out rational two-isogenies. Write-up tested the cubic 108 minus 27 b squared (four modulo eight) and said D was undefined. Independent: Frobenius D is five modulo eight and differs from the cubic.

### What is happening

This is not about the hash-based signature scheme. The question names the Frobenius discriminant t squared minus four p and asks whether that quantity being five modulo eight confirms a depth-zero two-volcano on both the named curve and its twist. Arithmetic from the named group order gives t squared minus four p congruent to five modulo eight. The cubic 108 minus 27 b squared is four modulo eight and is a different integer. Over this field every odd order forces the asked residue, which is the same fact as no rational two-torsion.

### Why it matters

A reader who takes the cubic residue as the asked test will conclude the five-modulo-eight condition is not an invariant. On the named Frobenius discriminant it holds, and it holds for every odd-order curve over this field. Named curve bytes are unchanged. The seed stream was not rerun.

## FND-102924 — Wrong curve family (a=-3 vs a=0) and psi_3(0) bug falsely reject 3-torsion of (0, +-42)

- Severity: **informational** · Reviews: 2
- Full record: [FND-102924](https://shrincs.review/findings/FND-102924/)

GRV-068588 answers TASK-079470 (y^2 = x^3 + b, a = 0) using a = -3 (y^2 = x^3 - 3x + 1764) and mis-evaluates psi_3(0) = 12B - A^2 = 21159 instead of -A^2. On y^2 = x^3 + 1764, psi_3(0) = 0, [3](0, +-42) = O, and Cornacchia gives exact #E = 3 * 13 * C_516.

### What is happening

This discrepancy is in a P-521 curve-family note rather than SHRINCS or node code. The underlying question targets a = 0 (y^2 = x^3 + b), not a = -3. On y^2 = x^3 + 1764, (0, 42) and (0, p - 42) are exact 3-torsion: slope at x = 0 is zero, [2](0, 42) = (0, p - 42), and [3](0, 42) = O. Separately, setting x = 0 in psi_3(x) = 3x^4 + 6Ax^2 + 12Bx - A^2 gives -A^2 (0 for A = 0, -9 for A = -3), not 12B - A^2 = 21159.

### Why it matters

Deployed P-521 parameters, SHRINCS, and node verification are unaffected. However, a reader relying on the note wrongly concludes that square b values in y^2 = x^3 + b avoid forced 3-torsion and adopts a wrong formula for psi_3(0).

## FND-103175 — SEA sieve uses wrong ell | #E(F_ell); true ell | #E(F_p) drops below 20% at ell=5

- Severity: **informational** · Reviews: 2
- Full record: [FND-103175](https://shrincs.review/findings/FND-103175/)

GRV-068451 tests ell | #E(F_ell) instead of ell | #E(F_p) over p = 2^521 - 1, aborting zero curves at ell=2,3 and getting 146 survivors at ell=97. True SEA early-abort leaves 187 (ell=2), 119 (ell=3), 88 (ell=5, 15.07% < 20%), and 74 (ell=7), matching GL_2 theory (L=5, E=96.32).

### What is happening

This discrepancy is in a P-521 sieve note, not SHRINCS or node code. Early-abort point counting rejects a curve when a small prime divides its order over the 521-bit prime field, not the curve reduced modulo the small prime. Reducing modulo the small prime aborts zero curves at primes 2 and 3 and leaves 146 at prime 97, whereas true divisibility over the 521-bit field leaves 187 survivors (32.02 percent) at prime 2, 119 (20.38 percent) at prime 3, and 88 (15.07 percent) at prime 5, already below 20 percent.

### Why it matters

Deployed P-521 parameters, SHRINCS, and node verification are unaffected. However, a reader or implementer relying on the note adopts an invalid early-abort criterion and wrongly concludes small-prime sieving cannot remove 80 percent of candidates by prime 97.

## FND-103451 — Negation does not preserve low-k curves; record redefines low-k and mislabels field automorphism

- Severity: **informational** · Reviews: 2
- Full record: [FND-103451](https://shrincs.review/findings/FND-103451/)

GRV-068568 redefines TASK-075988's low-k (embedding degree ord_n(p) <= 10^6) as small b / Hamming weight, falsely calls b -> -b a field automorphism, and misses twist pairing n_twist = 2p + 2 - n. Negation does not preserve low-k curves, and pairing {+b, -b} per seed gives 2*rho - P(both) (~2x).

### What is happening

This discrepancy is in a P-521 curve-search note, not SHRINCS or node code. First, the underlying question defines low-k as small embedding degree, not small parameter values. Second, negation is not a field automorphism of a prime field above characteristic two, and does not preserve small values or Hamming weight. Third, because the prime is congruent to 3 modulo 4, negating the constant maps a curve to its quadratic twist, changing its group order and embedding degree; testing both signs per seed therefore yields two distinct trials and nearly doubles the per-seed hit rate whenever simultaneous low-k twist pairs are rare.

### Why it matters

Deployed P-521 parameters, SHRINCS, and node verification are unaffected. However, a reader relying on the note adopts a wrong definition of embedding degree, a false claim that negation is a field automorphism, and a wrong factor-of-two analysis of twist-paired seed searches.
