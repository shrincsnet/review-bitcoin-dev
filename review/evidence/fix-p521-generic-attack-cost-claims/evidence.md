# Recorded evidence — Correct multi-target rho, lattice and SHAKE256 preimage cost claims

Question: Do the generic attack-cost claims (multi-target rho, HNP lattice bound, SHAKE256 preimage) match the correct models?

## FND-098424 — Amortized sqrt(M) rho formula is not the first-of-M cost

- Severity: **informational** · Reviews: 2
- Full record: [FND-098424](https://shrincs.review/findings/FND-098424/)

Misalignment cross-check of the P-521 multi-target Pollard-rho null result: confirmed. Its sqrt(pi*n/(2*s*M)) table is the amortized per-key batch cost, not first-of-M work; first-of-M stays at 127.033 and 260.326 bits until direct enumeration.

### What is happening

This concerns another review record, not SHRINCS itself. Those levels are not total work to resolve the first of M targets, so the label is wrong. A collision between walks on two targets gives a relation between two unknown scalars and resolves neither; only a known-base collision resolves one. With a known-base steps and b target steps, useful collisions scale as a*b over the curve order; constant success needs a*b of that order, so two square roots in total, independent of M. The formula is the per-target average for solving all M in one batch, or M-parallel wall-clock time. At M = 2^40 first-target work stays on the single-target plateau: 127.033267 and 260.325748 bits.

### Why it matters

Yes, for record accuracy: reusing the table as an exact first-of-M cost understates first-target work by 20 bits on both curves. The widening and gap are unaffected.

## FND-098475 — P-521 lattice record uses short-DLP basis and nearest-peak error bound

- Severity: **informational** · Reviews: 2
- Full record: [FND-098475](https://shrincs.review/findings/FND-098475/)

Misalignment cross-check of GRV-065197: confirm. The short-DLP lattice omits the alpha_r correction required for full-width 521-bit keys (no-wrap fails for every l>=1); the nearest-peak error bound ignores Fejer tails. Clean-room sampling gives median log2(V/det)=+60 at s=48, n=54, not -19.13.

### What is happening

That lattice is the short-discrete-logarithm construction; its no-wrap condition r >= 2^(m+l) + (2^l - 1)d fails for every l >= 1 because the P-521 order r is below 2^521 while the right side is at least 2^522. The general-discrete-logarithm lattice of Ekerå (arXiv:1905.09084, section 6.2) adds first-row residue terms the record omits. Its error bound ignores Fejér-kernel tails too: one run lies within half a unit 77.6 percent of the time and the 99th-percentile offset is 10.8 units, so for 54 runs the median ratio is about +60 bits, not -19.

### Why it matters

Yes. The record presents the 12 percent oversampling rule and its negative margins as reusable resource estimates for extreme tradeoff parameters. With the correct lattice and error distribution they fail; the sub-one vector count is an artefact of the simplified model.

## FND-098659 — SHAKE256 preimage security for 512-bit and 1024-bit outputs is 256 bits, not 512 bits

- Severity: **informational** · Reviews: 2
- Full record: [FND-098659](https://shrincs.review/findings/FND-098659/)

A null-result record claims SHAKE256 preimage resistance is min(output, 512) = 512 bits for outputs of 512 bits or more, leaving only collision work below P-521 Pollard rho. For outputs up to the 1088-bit rate, a 4-block meet-in-the-middle bounds preimage work to 2^257 permutation calls (256 bits).

### What is happening

This discrepancy does not affect node code, which uses SHA-512 rather than SHAKE256 for P-521 Schnorr. In an invertible sponge permutation (Keccak-f[1600], rate 1088 bits, capacity 512 bits), SHAKE256 generic preimage security is min(output length, 256) bits per NIST FIPS 202. For any output width up to 1088 bits, a 4-block meet-in-the-middle across the 512-bit capacity finds a preimage in ~2^257 permutation evaluations.

### Why it matters

Readers are told 512-bit or 1024-bit SHAKE256 preimage uses enjoy 512-bit classical security when both collision and preimage resistance up to 1088 bits sit at ~256 bits, ~4.3 bits below P-521 Pollard rho. Reference SHA-512 signing and verification remain unaffected.
