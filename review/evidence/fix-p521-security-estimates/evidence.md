# Recorded evidence — Correct P-521 security-margin and attack-cost estimates

Question: Should the P-521 grinding-capacity, lattice-gap, embedding-degree, Cheon, and modular-polynomial cost claims be replaced with the exactly computed values?

## FND-092439 — P-521 G has 521-bit choice, k<=2000 is 10.97 bits, and seed is bounded by 160 bits

- Severity: **informational** · Reviews: 3
- Full record: [FND-092439](https://shrincs.review/findings/FND-092439/)

GRV-061319 claims P-521's index and base point G each contribute 0 bits of grinding capacity while its seed is unbounded a priori. FIPS 186-2 allows any of n-1 (~2^521) points as G (521 bits, 520 even-Y), offset k<=2000 gives 10.97 bits, and the seed is <=160 bits (24.91 for 1997).

### What is happening

This finding is about an archived grinding-capacity record rather than SHRINCS or P-521 security itself. All three P-521 components contradict both the underlying question and the record's own definition. First, FIPS 186-2 allows any order-n point as G without verifiable derivation; on prime-order P-521 (CURVE_N, src/crypto/p521.cpp, lines 94-112), all n - 1 non-identity points qualify, giving log2(n - 1) = 521.00 bits for G (520.00 bits even-Y), not 0 bits. Second, the question's k <= 2000 is the drand48 candidate offset (log2(2001) = 10.97 bits), not the fixed SHA-1 counter. Third, FIPS 186-2 fixes seeds at 160 bits (never unbounded), and 1997 timestamps span 31,536,000 seconds (24.91 bits).

### Why it matters

The Curve448 conditional 0-bit analysis stands, but all three P-521 components are miscounted, zeroing out G's 521-bit domain and misstating k and the seed ceiling.

## FND-091674 — Bleichenbacher FFT vs HNP lattice gap is ~6 decimal orders of magnitude, not two

- Severity: **informational** · Reviews: 4
- Full record: [FND-091674](https://shrincs.review/findings/FND-091674/)

Confirms MIS-001807 on GRV-059865: GRV-059865 L107 and L144-145 claim HNP lattice needs 'about two orders of magnitude fewer signatures' than 2^26-2^27 Fourier attacks. Its own numbers (6.71e7-1.34e8 vs 60-66) give a 1.02M-2.24M ratio (~6.01-6.35 decimal orders), and 2^26 is a heuristic point.

### What is happening

Dividing 67,108,864 by 66 gives 1,016,801, and dividing 134,217,728 by 60 gives 2,236,962. In decimal orders of magnitude (base-10 logarithm), that gap is 6.01 to 6.35—roughly six orders of magnitude, not two. In addition, the 67-million-signature figure is a memory-balanced heuristic operating point under a specific 19-round pairwise-difference merging model rather than a general lower bound on every Bleichenbacher variant.

### Why it matters

The underlying Fourier bias and lattice thresholds are unaffected, and no implementation is broken. However, understating a million-fold sample gap by a factor of 10,000 ("two orders of magnitude") materially distorts the practical comparison between Fourier and lattice attacks on biased nonces.

## FND-102774 — P-521 embedding degree is exactly (n - 1) / 4 (519 bits), not an unpinned 68-bit lower bound

- Severity: **informational** · Reviews: 3
- Full record: [FND-102774](https://shrincs.review/findings/FND-102774/)

Using the complete factorization n - 1 = 2^3 * 7 * 11 * 1283 * 1458105463 * 1647781915921980690468599 * P_391, exact modular exponentiation proves ord_n(p) = (n - 1) / 4 (519 bits). An archived note leaves the 471-bit cofactor unfactored and reports only a 68-bit floor (451 bits below exact).

### What is happening

This discrepancy is in a P-521 embedding-degree note and does not affect SHRINCS or the node verifier in `src/crypto/p521.cpp`. The 471-bit cofactor splits into an 81-bit prime (1,647,781,915,921,980,690,468,599) and a 391-bit prime, completing the factorization of order minus one (whose small factor is 2^3, not 2). Testing all seven prime divisors proves that raising the field prime to (order - 1) / 4 gives 1, raising to (order - 1) / 8 gives -1, and dividing (order - 1) / 4 by any prime factor never gives 1. The exact embedding degree is therefore (order - 1) / 4 (519 bits).

### Why it matters

Pairing-attack immunity and the comparison curve's (order - 1) / 6 result stand. However, readers relying on the note treat P-521's exact embedding degree as an open problem bounded only at 68 bits instead of an established 519-bit value.

## FND-102825 — P-521 Cheon comparison misses n+1 factor 22,193,543 and full divisors, reversing dominance

- Severity: **informational** · Reviews: 3
- Full record: [FND-102825](https://shrincs.review/findings/FND-102825/)

GRV-068113 compares only <=10^6 factors (790,328 vs 450) and claims >235b Cheon security with (n-1) dominating. Exact factorizations give n+1 cost 2^243.89 at d=450*22,193,543 and global min 2^174.59, while n-1 reaches 2^195.26 at d=2^130.48 (40.2b below 235b), reversing operation-count dominance.

### What is happening

This discrepancy is in a P-521 Cheon-bound note rather than in SHRINCS or node consensus code. Stopping at 10^6 omits the 25-bit prime 22,193,543 and larger primes dividing order plus one, and omits the 81-bit prime dividing order minus one. Including 22,193,543 gives divisor 9,987,094,350 and plus-one cost 2^243.89 (already below 2^250.70). Across all divisors, order minus one reaches 2^195.26 (40.2 bits below the stated 235-bit floor), while order plus one reaches 2^174.59 (20.7 bits below minus one), reversing operation-count dominance.

### Why it matters

Deployed P-521 Schnorr exposes no auxiliary-power oracle, and even 2^174.59 stays well above 2^128. However, a reader relying on the note overstates P-521's Cheon security by 40 to 81 bits and takes the wrong variant as the tighter operation-count bound.

## FND-102881 — Modular-polynomial reduction share is 1.19%, not under 1%, at 14 mults

- Severity: **informational** · Reviews: 3
- Full record: [FND-102881](https://shrincs.review/findings/FND-102881/)

GRV-068510 headlines '<1% of SEA work' and '0.01-0.9% of the minimal sweep at most' at 1-14 field-mult equivalents, yet its own 14-mult cost (1134/81) over 230.44M reductions gives 1.192% (1.190% net) of the 270.72B minimal sweep (1% crossed at k=11.75).

### What is happening

This discrepancy is in a P-521 cost-comparison note rather than in SHRINCS or node consensus code. Using the note's own counts (230,437,640 gross reductions, 230,043,055 net saved) and minimal sweep denominator (62 counts of 4,366,434,607, or 270.72 billion multiplications), 14 field-multiplication equivalents equals 1.192% gross (1.190% net), crossing 1% at 11.75 equivalents. The 0.01% lower bound is also off: 1 equivalent equals 0.085% of the minimal sweep.

### Why it matters

Deployed P-521, SHRINCS, and node verification are unaffected, and the pre-reduced memory sizes (26.04 MB and 51.74 MB) remain exact. However, a reader quoting the headline or realistic-range bound understates the minimal-sweep reduction share at 14 equivalents as under 1% (at most 0.9%) instead of 1.19%.
