# Recorded evidence — Fix incorrect random-walk, zero-nonce and x-only oracle claims in the P-521 notes

Question: Should the notes correct the cycle-length law, the one-step lookahead 2-cycle claim, the zero-nonce ratio and the x-only twist-oracle information count?

## FND-096497 — False cycle-length law in a P-521 lookahead null result

- Severity: **informational** · Reviews: 3
- Full record: [FND-096497](https://shrincs.review/findings/FND-096497/)

Independent check of a misalignment on a P-521 lookahead null result: confirmed. Repeated-block 2m-cycles have rate 2^-(2m-1) r^-m, not (2r)^-(2m-1); at r=2^10 the record's k=23 bound fails and the 26-cycle family gives T*p=2^105.33.

### What is happening

That law fails for repeated-block fruitless cycles. In P_t = s_t(P_{t-1} + M_{i_t}), repeating block M_1,...,M_m twice with s_1 = s_{m+1} = -1 and other signs +1 returns to P_0 after 2m steps. The first block is free and only its repetition costs r^-m. The final sign is forced, leaving 2m-1 random signs, so one orientation has rate 2^-(2m-1) r^-m, not (2r)^-(2m-1). For m = 2 the exact four-cycle rate is (r-1)/(8r^3).

### Why it matters

At the record's P-521 scale with r = 2^10, k = 23 catches only lengths through 24, while m = 13 (length 26) has rate 2^-155 and expected count T*p = 2^105.33, above one. Its survival criterion fails, so the minimum-k table, speculative cost and P-521 conclusion do not hold. This family alone forces k at least 41 for one orientation, or 45 with all repeated odd-parity patterns. Curve bytes are unchanged.

## FND-096513 — One-step lookahead retains same-index 2-cycles and the zero counts fail

- Severity: **informational** · Reviews: 3
- Full record: [FND-096513](https://shrincs.review/findings/FND-096513/)

A merged null-result says stateless one-step lookahead removes 2-cycles and reports counts 0/1/0 at r=16/32/64. The standard rule leaves same-index cycles at rate 1/(2r^2)+1/(8r^3); an exact P-521 witness G->-4G->G gives expected counts ~102/62/8, plus clean-room toy and 20k-state P-521 samples.

### What is happening

This is a mathematical accounting claim, not a node code defect. The stated rule removes the plain two-step cycle but leaves a same-index 2-cycle whenever one endpoint or both moves its index. On P-521 the points G, 3G and 4G give G -> -4G -> G with index 1 twice: G is even-Y, 3G and 4G odd-Y, and the selector maps G and 3G to branch 0 and 4G to branch 1. The residual rate 1/(2r^2) + 1/(8r^3) predicts about 102, 62 and 8 cycles, not 0, 1 and 0.

### Why it matters

The claim that 2-cycles are removed, and the near-zero table, cannot be supported. Later work assuming residual trapping starts at 4-cycles rests on a false premise; the qualitative need for cycle escape and the security estimate are unchanged. Curve constants are unchanged.

## FND-096552 — The nine-bit gap raises the chance of a zero nonce

- Severity: **informational** · Reviews: 2
- Full record: [FND-096552](https://shrincs.review/findings/FND-096552/)

Independent stdlib: CURVE_N blob bb13073c MATCH, 2^512 < n < 2^521. P(k=0) for uniform 512-bit is 2^-512; vs 1/n the ratio is n/2^512 ≈ 511.999 (about 2^9). GRV-063862 denies any rise and uses ECDSA s=k^-1(e+rx). VerifySchnorr is R=sG-eP. No compile.

### What is happening

This is not about the hash-based signature scheme. The cited order is a 521-bit prime above two-to-the five hundred twelve. Against a nonce drawn uniformly from the whole residue ring, the chance of exact zero is one over the order, about two-to-the-minus five hundred twenty-one. Drawing uniformly from a 512-bit box instead raises that chance by the order divided by two-to-the five hundred twelve, about five hundred twelve. The verifier computes response times generator minus challenge times key, not the inverse-nonce equation.

### Why it matters

Later work that treats the nine-bit gap as harmless for the zero-nonce boundary, or that treats the inverse-nonce equation as this verifier, is reading those two errors. Named curve bytes are unchanged. No signatures were made here.

## FND-097325 — x-only twist queries reveal only sign classes, not exact d mod 35

- Severity: **informational** · Reviews: 2
- Full record: [FND-097325](https://shrincs.review/findings/FND-097325/)

A null-result record says x-only twist queries reveal exactly d mod 35, 5.1293 bits. An x-only answer cannot separate k from minus k, so the separate order-5 and order-7 queries it describes give 12 sign classes and 3.472 bits, not 35 classes.

### What is happening

The multiples are different points, but an x-only answer does not show the whole point. A point and its negative share the same x coordinate, so residue k and residue minus k always give the same answer. Modulo 5 there are only three distinct x answers, and modulo 7 only four. The two separate queries therefore reveal twelve combined sign classes, about 3.47 bits for a uniform residue. Even one query against a point of order 35 gives eighteen sign classes, about 4.16 bits. Neither reaches the exact residue or 5.13 bits.

### Why it matters

It matters for the record's headline number and for anyone sizing this leakage channel. The record already applies the same sign ambiguity to the larger smooth cofactor, so the correction is internal to its own reasoning. The pinned verifier still rejects twist inputs, so no deployed check is weakened by this correction.
