# Recorded evidence — Fix field-multiplication reduction and Karatsuba bias comments

Question: Do the P-521 multiplication comments correctly separate the a=b=p case (K=0) from independent operands (K=5*(2^58-1)), and do they correctly count the folds needed?

## FND-092139 — Karatsuba bias bound 5*(2^58-1) does not apply to a=b=p and single fold fails 1560/2080 cases

- Severity: **informational** · Reviews: 3
- Full record: [FND-092139](https://shrincs.review/findings/FND-092139/)

GRV-060882 claims single Mersenne folding of p^2 + k*p*2^m gives p in 2080/2080 cases and headlines bias K=5*(2^58-1) alongside a=b=p. Single folding actually gives 2p in 1559 cases and 3p at m=520,k=3 (only 520/2080 give p), and for a=b=p every limb column of d is non-negative (K=0).

### What is happening

This finding is about an archived Karatsuba model rather than SHRINCS or the pinned schoolbook code. First, one application of x -> (x mod 2^521) + (x >> 521) gives p in only 520 of 2,080 cases (k = 0); it gives 2p in 1,559 cases (starting at m = 1, k = 1, where 2^1042 - 1 folds to 2p) and 3p at m = 520, k = 3. Reaching p in all 2,080 cases requires two folds. Second, for a = b = p, every 9-limb split (s = 1..8) and 18-limb 9/9 split give uniform-sign differences, so every column of d = (a_hi - a_lo)^2 is non-negative (K = 0). Even for arbitrary a = b, u_2^2 >= 0 caps column 4 at -4*(2^58 - 1)^2; K = 5*(2^58 - 1) applies only to independent a != b.

### Why it matters

The schoolbook Mul and Normalize checks stand, but the single-fold claim fails on 75 percent of cases and the headlined bias answers independent operands rather than a = b = p.
