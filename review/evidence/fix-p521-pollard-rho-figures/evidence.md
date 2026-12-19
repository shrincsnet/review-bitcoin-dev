# Recorded evidence — Correct Pollard-rho comparison and scaling figures for P-521

Question: Should the P-521 Pollard-rho comparison figures be recomputed from exact group orders and with the correct sign conventions?

## FND-104628 — P-521 vs Brainpool P512r1 Pollard rho gap is 4.792 bits (27.70x), not 4.5 bits or 20.05x

- Severity: **informational** · Reviews: 3
- Full record: [FND-104628](https://shrincs.review/findings/FND-104628/)

GRV-069249 claims the Pollard rho gap between P-521 and Brainpool P512r1 is 4.5 bits (22.6x) or 20.05x (comparing 2^260.326 to a rounded 2^256). Using exact RFC 5639 brainpoolP512r1 order (log2 = 511.4167), sqrt(pi*n/4) is 2^255.5341, giving a 4.7916-bit (27.70x) gap.

### What is happening

Both figures understate the true gap because Brainpool P512r1's group order is noticeably below two to the five hundred twelve (its base-two logarithm is five hundred eleven point four one six seven, not five hundred twelve). Evaluating the exact RFC 5639 order gives a negation-map Pollard rho cost of two to the two hundred fifty-five point five three four one rather than two to the two hundred fifty-six. Consequently, the exact Pollard rho gap is four point seven nine two bits, a factor of twenty-seven point seven zero — roughly thirty-eight percent larger than the claimed twenty point zero five ratio.

### Why it matters

This is an informational discrepancy in a recorded research note. The qualitative conclusion that the security difference is driven by group size rather than Mersenne prime structure still holds, and no pinned curve parameter or verifier code is affected.

## FND-105444 — Negation-map multi-target Pollard-rho speedup ratio over P-521 is inverted above sqrt(2)

- Severity: **informational** · Reviews: 3
- Full record: [FND-105444](https://shrincs.review/findings/FND-105444/)

A merged research note divides unquotiented multi-target Pollard-rho work sqrt(pi*n/(2M)) by negation-quotiented work sqrt(pi*(n+1)/(4M)) and writes sqrt(2)*sqrt((n+1)/n) > sqrt(2). The actual ratio is sqrt(2n/(n+1)) = sqrt(2)*sqrt(n/(n+1)) < sqrt(2), contradicting its bit-saving formula.

### What is happening

This finding is about an algebraic error in a merged research note, not about SHRINCS or the P-521 verifier. The exact speedup factor is inverted. Because (n + 1)/2 is slightly larger than n/2, quotienting by negation shrinks the search space by slightly less than a factor of 2, so the speedup must be strictly below sqrt(2). Dividing sqrt(pi*n/(2M)) by sqrt(pi*(n+1)/(4M)) gives sqrt(2n/(n+1)) = sqrt(2)*sqrt(n/(n+1)), which is strictly below sqrt(2), not above it. Taking base-2 logarithms gives 0.5 - 0.5*log2((n+1)/n) < 0.5 bits, which directly contradicts the note's own formula sqrt(2)*sqrt((n+1)/n) and its prose claiming a positive correction above 0.5 bits.

### Why it matters

No consensus rule, implementation, or leading-order 0.5-bit security estimate changes because the correction is of order 2^-522. However, the exact correction was the central deliverable of the note, and recording the reciprocal factor puts the exact speedup on the wrong side of sqrt(2).

## FND-105086 — Same-nonce ECDSA/P-521-Schnorr reuse recovers the key in O(1); Q-output scaling and Decaf448 rho err

- Severity: **informational** · Reviews: 2
- Full record: [FND-105086](https://shrincs.review/findings/FND-105086/)

An archived record puts same-key P-521 ECDSA+Schnorr at 2^256 and scales Q outputs positively (+log2 Q, +0.5 log2 Q). Two P-521 checks prove same-nonce reuse recovers d in O(1) ops, multi-target scaling subtracts log terms, and Decaf448 rho is 2^222.83 rather than 2^223.7.

### What is happening

These errors do not affect verification-only `src/crypto/p521.cpp`. First, sharing a nonce `k` between ECDSA (`s_E = k^-1(z + r*d) mod n`) and P-521 Schnorr (`s_S = sigma*k + e*d mod n`, `sigma in {+1, -1}`) yields `d = (s_S*s_E - sigma*z)*(sigma*r + e*s_E)^-1 mod n`, recovering `d` in `O(1)` operations rather than `2^256`. Second, multi-target `Q` scaling subtracts rather than adds log terms (`-0.5 log2 Q` for `Q`-key rho, unchanged for one key; `-log2 Q` for hash preimages), and even its inverted formula makes `256 + log2 Q` larger past `Q ~ 390`. Third, `log2(sqrt(pi/4)) = -0.1743` (not `+0.886`), giving Decaf448 `sqrt(pi*l/4) = 2^222.83`.

### Why it matters

Deployed verification code is unaffected. However, a wallet or HSM designer relying on this record will miss `O(1)` cross-scheme nonce-reuse key recovery and inherit inverted multi-target scaling and an overstated Decaf448 baseline.
