# Recorded evidence — Correct P-521 probability, percentile and ceiling figures in docs

Question: Should the statistical figures about P-521 (percentiles, smoothness probabilities, ceilings, uniqueness wording) be replaced with the exactly computed values?

## FND-104611 — P-521 |trace| is at the 15.94th percentile of Sato-Tate, not the 84th

- Severity: **informational** · Reviews: 3
- Full record: [FND-104611](https://shrincs.review/findings/FND-104611/)

GRV-069354 claims P(|x| <= 0.1255) = 0.8406 (84th percentile) under the Sato-Tate semicircle law. Exact integration gives P(|x| <= 0.1255455) = 0.159429 (15.94th percentile), while 0.840571 is the complementary upper tail P(|x| >= 0.1255455).

### What is happening

That confuses the cumulative distribution function with its complementary upper tail. Integrating the Sato-Tate semicircle density from minus zero point one two five five to plus zero point one two five five yields zero point one five nine four, placing the trace magnitude at the fifteen point nine fourth percentile (fairly close to zero). The reported zero point eight four zero six is one minus that cumulative probability — the upper tail probability of seeing a trace magnitude at least as large.

### Why it matters

This is an informational discrepancy in a recorded research note. Inverting the percentile flips the trace's apparent position from near the lower sixth of magnitudes to the upper sixth, though the qualitative conclusion that the trace is ordinary remains valid and no pinned parameter or verifier code is affected.

## FND-104044 — Prime-conditioned P-521 twist-cofactor rank is 80.10%-80.38%, not 77.7%

- Severity: **informational** · Reviews: 3
- Full record: [FND-104044](https://shrincs.review/findings/FND-104044/)

GRV-068815 models the >200k twist cofactor under prime-conditioned PNT-AP (P(l^k|n_twist)=1/phi(l^k), M'=0.06072164), yet places P-521 (A=35) at the 77.7th percentile. Exact prime-conditioned rank is 80.10% (strict), 80.24% (mid-rank), 80.38% (inclusive); 77.7% is unconditioned.

### What is happening

That percentile comes from an unconditioned divisibility model rather than the prime-conditioned model used throughout the rest of the note. When the main curve order is prime, no odd prime up to two hundred thousand divides it, which raises the divisibility probability of the twist order from one over the prime to one over the prime minus one. Summing the exact prime-conditioned probabilities up to the pinned curve's smooth factor of thirty-five places the pinned curve at eighty point one zero percent (strict), eighty point two four percent (mid-rank), or eighty point three eight percent (inclusive), not seventy-seven point seven percent.

### Why it matters

This is an informational discrepancy in a recorded research note. Mixing an unconditioned percentile into a prime-conditioned table understates the curve's rank within the stated distribution by about two point five percentage points. Pinned curve parameters and signature verification are unaffected.

## FND-104380 — Twist-cost distribution note states wrong Dickman median fraction 0.69 (2^180.1) instead of e^-1/2 (2^158.0)

- Severity: **informational** · Reviews: 3
- Full record: [FND-104380](https://shrincs.review/findings/FND-104380/)

GRV-065740 presents an exact Dickman largest-prime distribution for 522-bit P-521 twist orders with median fraction ~0.69 (~360 bits, 2^180.1 rho cost). Solving its own tail law P(>= alpha) = ln(1/alpha) = 0.5 gives alpha = e^-1/2 = 0.606531 (316.0 bits, 2^158.0 cost); 0.69 is the 62.9th percentile.

### What is happening

This is about a P-521 twist-distribution null-result note in this review, not about the SHRINCS signature scheme. Its claimed median row contradicts its own tail formula. Setting ln(1/alpha) equal to 0.5 gives a median fraction of e^(-1/2), which is 0.606531, not 0.69. For a 521-bit twist order from src/crypto/p521.cpp (lines 94-112), the true median largest prime is 316.0 bits and the median Pollard-rho cost is 2^158.0, not 360 bits and 2^180.1. At alpha = 0.69, the cumulative probability is 1 + ln(0.69) = 0.6289, making 0.69 the 63rd percentile rather than the median.

### Why it matters

No deployed P-521 parameter or Bitcoin verification rule is affected, and the note's qualitative conclusion that P-521's twist sits in the strongest eighth still holds. However, stating an exact median that is off by 44 prime bits and 22 bits of Pollard-rho work misleads downstream comparisons.

## FND-103423 — GRV-068595 uses first-digit q_ell as exact v_ell=1 for ell>=7, inflating P(S<=35) from 0.179134 to 0.184418

- Severity: **informational** · Reviews: 3
- Full record: [FND-103423](https://shrincs.review/findings/FND-103423/)

A merged twist-smoothness note treats q_ell = P(v_ell>=1) as P(v_ell=1) for primes 7..31 because ell^2 > 35. That includes ell^2+ mass inside S<=35 rows, inflating 11 rows (e.g. S=7, 21, 35 by 16.67%) and raising P(S<=35) from 0.179134416045 to 0.184417939107 (+0.5284 pp).

### What is happening

The first-digit divisibility probability measures the event that a prime divides the twist order to any power of at least one, including squares and higher powers. Because the square of any prime from seven through thirty-one already exceeds thirty-five, a smooth part at or below thirty-five requires that the prime divide the twist order to the first power exactly. Substituting the at-least-one probability for the exact-first-power probability folds the squared-and-higher probability mass into eleven rows of the table (such as seven, twenty-one, and thirty-five, each inflated by one-sixth), overstating the cumulative probability at or below thirty-five by zero-point-five-three percentage points (zero-point-one-eight-four-four-one-eight instead of the exact zero-point-one-seven-nine-one-three-four).

### Why it matters

This is an informational numerical discrepancy in a recorded research note. A downstream check comparing empirical twist-smoothness percentiles against the table's twelve-digit figures would compare against overstated rows and totals. The pinned curve parameters and signature verification rules are unaffected.

## FND-103015 — Prime-power 3-adic GL2 local factors raise the k <= 10^6 ceiling from 1.65647 to 2.12975

- Severity: **informational** · Reviews: 2
- Full record: [FND-103015](https://shrincs.review/findings/FND-103015/)

GRV-068637 claims an exact k <= 10^6 GL2 ceiling of 1.65647 (k=266,133) via squarefree prod rho_l. Because 9 || (p-4) for p=2^521-1, exact GL2(Z/3^e Z) gives rho(9)=22/15 and rho(3^e)=8/5 (e>=3), raising the true max to 6336/2975 = 2.12975 at k=82,593 (14,335 exceed 1.65647).

### What is happening

This bound error is in the merged note, not in SHRINCS or P-521. Evaluating only squarefree prime products omits odd prime powers `l^e` dividing `k`. Because `p - 4 = 2^521 - 5` is divisible by `9` (and not `27`), the local characteristic discriminant vanishes modulo `3` and splits `3`-adically at level `27`, raising the `3`-adic factor from `6/5 = 1.2` at `3` to `22/15 = 1.46667` at `9` and `8/5 = 1.6` for all `3^e` with `e >= 3`. Across `k <= 10^6`, the true maximum is `6,336/2,975 = 2.12975` at `k = 82,593`, and `14,335` values exceed `1.65647`.

### Why it matters

Pinned P-521 parameters (`src/crypto/p521.cpp` lines 94-112), Schnorr verification (`doc/p2mr-pqc.md` lines 167-178), and the qualitative conclusion that small embedding degrees remain negligible are unaffected. However, readers citing `1.65647` as an exact `k <= 10^6` upper bound understate the true local-factor ceiling by `28.57%`.

## FND-103625 — A probability estimate is presented as a uniqueness proof for the P-521 seed

- Severity: **informational** · Reviews: 2
- Full record: [FND-103625](https://shrincs.review/findings/FND-103625/)

A P-521 report uses a small expected count of matching pairs to assert that the published seed must be unique for any hash. The calculation bounds a probability under a model. It cannot certify uniqueness for a fixed function. The published parameter check is unaffected.

### What is happening

This is a reasoning error in a research note about P-521, outside SHRINCS itself. An average over possible functions describes the model. It cannot certify a particular function. Having more possible results than seeds leaves room for every seed to get its own result. It also leaves room for two seeds to share one.

### Why it matters

A reader could cite uniqueness as a fact established by the published numbers. The check confirms that the published seed gives the recorded value. Whether any other seed gives that value is a separate question. No change to a parameter or a verification rule follows.
