# Recorded evidence — Correct divisor and factorization claims in the P-521 Cheon and twist analysis

Question: Should the P-521 Cheon-attack and twist notes be corrected to use the complete factorizations of n+1, the C_513/C_502 cofactors and the twist order?

## FND-096146 — C_513 is not a balanced 256-bit split; a 25-bit factor already divides it

- Severity: **informational** · Reviews: 3
- Full record: [FND-096146](https://shrincs.review/findings/FND-096146/)

Independent stdlib: hypothetical d=450 / sqrt(C_513) columns MATCH 2^256.09. C_513%22193543==0 so not a balanced 256-bit semiprime. GRV-057754 four-factor product equals C_513; d=2*9*q25*q145 is in (2^121,2^200) at 2^174.59. No Cheon, no ECM.

### What is happening

This is not about the hash-based signature scheme. The cofactor is divisible by 22193543, a 25-bit integer, so it is not a balanced 256-bit product. The published four-factor splitting of that cofactor equals it exactly. One composite divisor built from those factors sits inside the record's own band from 2^121 through 2^200 and costs about 2^174.59. The 2^256.09 figure still matches the divide-by-450 identity.

### Why it matters

Later work that treats 2^256.09 as the auxiliary-input cost of this cofactor, or that treats the cofactor as an unfactored balanced semiprime, is reading a hypothetical the integers already refute. Ordinary verification still publishes no auxiliary powers.

## FND-105350 — P-521 n+1 note claims [2^121, 2^260] Cheon window is empty, missing 72 divisors including q145

- Severity: **informational** · Reviews: 2
- Full record: [FND-105350](https://shrincs.review/findings/FND-105350/)

GRV-070151 asserts that P-521's n+1 and its 513-bit cofactor have no divisor in [2^121, 2^260] and no auxiliary-subgroup speedup exists. Exact factorization n+1 = 450*22193543*q75*q145*q270 yields 72 divisors in [2^121, 2^260] with Cheon costs down to 2^174.59 (plus-side) / 2^134.75 (sqrt form).

### What is happening

This discrepancy is in the analysis note itself, not in SHRINCS, P-521, or the node code (`src/crypto/p521.cpp`, lines 94–112). The `513`-bit cofactor is composite: `n + 1` factors completely as `450 * 22193543 * q_75 * q_145 * q_270` with prime factors of `25`, `75`, `145`, and `270` bits. Consequently, `72` distinct divisors of `n + 1` fall inside `[2^121, 2^260]`, including `q_145` (`145` bits) and `q_75 * q_145` (`219` bits). Under auxiliary-input Cheon bounds, those divisors drop well below the `M = 2^20` multi-target Pollard-rho baseline of `2^250.83` (down to `2^174.59` for `sqrt(n/d) + d`, or `2^134.75` for `sqrt(n/d) + sqrt(d)`).

### Why it matters

Deployed P-521 Schnorr exposes no auxiliary-input oracle, and restricting strictly to `d <= 450` still exceeds `2^256.09`. However, the archived note's broad claim that `[2^121, 2^260]` is empty is factually false and should not be cited.

## FND-105362 — Twist quotient note misses d in {3,4,6,12} dividing both C_516-1 and n_twist+1

- Severity: **informational** · Reviews: 1
- Full record: [FND-105362](https://shrincs.review/findings/FND-105362/)

GRV-070435 correctly factors C_516 +/- 1 below 200,000 (C_516 = n_twist/35) but falsely claims none of its divisors divide n_twist +/- 1 except 2. Because n_twist + 1 = 35*(C_516 - 1) + 36 and 12 | (C_516 - 1), gcd(C_516 - 1, n_twist + 1) = 12, so d in {3,4,6,12} transfer and save up to 1.792 bits.

### What is happening

This discrepancy is in the analysis note itself, not in SHRINCS, P-521, or the node code (`src/crypto/p521.cpp`, lines 109–112). Because `n_twist = 35 * C_516`, the full twist order satisfies `n_twist + 1 = 35 * (C_516 - 1) + 36`. Since `12 = 2^2 * 3` divides both `36` and `C_516 - 1` (with `gcd = 12` exactly), all four nontrivial divisors `3`, `4`, `6`, and `12` from the note's own list divide `n_twist + 1` as well as `C_516 - 1`. Under the note's own Cheon formula at `N = n_twist`, `d = 12` yields `1.792` bits of reduction (`0.792`, `1.000`, `1.292`, `1.792` bits for `3, 4, 6, 12`), contradicting its claim that only `2` transfers.

### Why it matters

A `1.792`-bit saving does not threaten P-521 or Bitcoin verification, and `C_516`'s `200,000`-smooth factorizations remain accurate. However, the archived note's transfer claim is mathematically false.

## FND-105424 — C_502 has 31-bit prime factor <2^32; d=790328 is not best Cheon divisor

- Severity: **informational** · Reviews: 3
- Full record: [FND-105424](https://shrincs.review/findings/FND-105424/)

GRV-070414 claims d=790328 gives the best Cheon cost 2^250.704 and C_502 has no small factor, missing 31-bit prime factor q1=1458105463 (<2^32) that lowers cost to 2^235.483 and known q2=1647781915921980690468599 that lowers it to 2^195.260.

### What is happening

This discrepancy does not affect P-521 curve parameters or Bitcoin node verification. However, the `502`-bit cofactor has a `31`-bit prime factor `1,458,105,463 < 2^32`, which lowers Cheon cost `sqrt((n - 1)/d) + sqrt(d)` to `2^235.483` (`15.221` bits lower). Combining `790,328` with `1,458,105,463` and the already-known `81`-bit prime factor `1,647,781,915,921,980,690,468,599` lowers the global `n - 1` Cheon bound to `2^195.260` (`55.444` bits below `2^250.704`).

### Why it matters

Deployed P-521 Schnorr verification (`doc/p2mr-pqc.md` lines 167-178, `src/crypto/p521.cpp` lines 459-494) exposes no static-DH power oracle and remains unaffected. A reader relying on the record would falsely conclude that the `502`-bit cofactor has no prime factor below `2^32` and overstate the `(n - 1)` Cheon bound by `15.221` to `55.444` bits.

## FND-105417 — The 516-bit P-521 twist quotient is composite; actual multi-target rho cost is 30.21 bits below the curve

- Severity: **informational** · Reviews: 3
- Full record: [FND-105417](https://shrincs.review/findings/FND-105417/)

GRV-070417 computes P-521 twist multi-target Pollard-rho cost from composite q=n_twist/35 (516 bits), claiming a 2.56-bit gap. In fact n_twist = 5*7*69697531*635884237*q461 where q461 is 461 bits, so actual twist rho cost is 220.61/215.61/210.61 bits (30.21 bits below the curve).

### What is happening

The 516-bit quotient after dividing the twist order by 35 is composite, not prime. It factors further as 69,697,531 times 635,884,237 times a 461-bit prime. Under Pohlig-Hellman reduction, generic discrete-logarithm work on the twist is governed by the largest prime-order subgroup rather than the unfactored composite quotient. Evaluating the record's own cost formula on the 461-bit prime subgroup gives about 220.61, 215.61, and 210.61 bits—a constant gap of 30.21 bits below the curve, not 2.56 bits.

### Why it matters

Yes for accurate security accounting, though consensus and node code are unaffected because the 461-bit prime twist subgroup still exceeds 210 bits under the record's formula at two to the 40 targets. The record overstates twist security by 27.65 bits and reports a false 2.56-bit gap.
