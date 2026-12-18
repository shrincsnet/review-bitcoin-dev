# Recorded evidence — Correct verification-edge-case and distribution-bias statements for P-521

Question: Should the documentation correct its claims about a zero second scalar, mod-p reduction distance, bit-520 j-invariant bias and the planting budget?

## FND-100848 — A zero second scalar reconstructs minus e times P, not infinity

- Severity: **informational** · Reviews: 3
- Full record: [FND-100848](https://shrincs.review/findings/FND-100848/)

Question asked whether z=0 is accepted by R=sG-eP or needs an extra nonzero check. Write-up says z=0 makes R the point at infinity so the infinity check fails. Independent: s=0 is below n; the joint loop adds only -eP; infinity only if e=0.

### What is happening

This is not about the hash-based signature scheme. The documented check fails when the first integer is at least the field prime, the second is at least the group order, or the public point is invalid, then rebuilds the nonce point as the second integer times the generator minus the challenge times the public point. Zero is below the group order. Rebuilding with a zero second integer yields minus the challenge times the public point, which is infinite only if the challenge is zero. The question asked whether a zero second integer is accepted by that rebuild or needs an extra nonzero check.

### Why it matters

A reader who equates a zero second integer with the point at infinity will think consensus already rejects it, and will miss that the rebuild is a finite point for every nonzero challenge. Named curve bytes are unchanged.

## FND-102299 — P-521 1024-bit mod-p TV formula targets [0, p-1], not [1, p-1]

- Severity: **informational** · Reviews: 2
- Full record: [FND-102299](https://shrincs.review/findings/FND-102299/)

GRV-068230 answers TASK-079473 with TV(X mod p, U_{[0,p-1]}) = 2^-521*(1 - 2^503/p) < 2^-521. Against the requested nonzero uniform U_{[1,p-1]}, exact unconditional TV is 2^-520*(p - 2^503)/(p - 1) > 2^-521 (2p/(p-1)x larger), and conditional nonzero TV is (r-1)(p-r)/((N-q-1)(p-1)).

### What is happening

This discrepancy is in a P-521 reduction-bias note rather than in SHRINCS or node consensus code. The reported formula is the total variation distance from uniform on all p residues [0, p - 1], including zero, not from uniform on the p - 1 nonzero residues [1, p - 1]. Against uniform on [1, p - 1], unconditional reduction modulo p places probability (2^503 + 1)/2^1024 on zero and compares nonzero residues to 1/(p - 1), yielding exact distance 2^-520 * (p - 2^503)/(p - 1), which is 2p/(p - 1) times larger and strictly exceeds 2^-521. Conditioning out zero yields (r - 1)(p - r)/((N - q - 1)(p - 1)), which also differs from the reported formula.

### Why it matters

P-521 parameters, SHRINCS, node verification, and the headline bound below 2^-503 are unaffected. However, a reader or implementer reusing the reported formula or < 2^-521 bound for the nonzero target [1, p - 1] understates unconditional total variation distance by more than a factor of two.

## FND-102333 — Bit-520 restriction excludes half of P-521 j-invariants (TVD ~ 1/2, not 2^-520) and j(c) misses 4x

- Severity: **informational** · Reviews: 3
- Full record: [FND-102333](https://shrincs.review/findings/FND-102333/)

GRV-068144 claims bit_520(c)=0 causes <= 2^-520 j-distribution bias (<< 2^-25) and writes j=1728c/(27+4c). Because true j(c)=6912c/(4c+27) is a bijection onto F_p\{0,1728}, c < 2^520 excludes half of all j-invariants: exact TVD > 1/2 unconditionally (~1/2 on QR curves), 2^24x above 2^-25.

### What is happening

This discrepancy is in the note's algebra and probability metric, not in SHRINCS or P-521. First, for `y^2 = x^3 - 3x + b` with `b^2 * c == -27 (mod p)`, the true `j`-invariant is `j(c) = 6912*c/(4c+27)`, four times the note's formula. Second, `j(c)` is a bijection onto `F_p \ {0, 1728}`: restricting `c < 2^520` completely excludes half of all valid `j`-invariants (`2^520 - 1` of `2^521 - 3`) while doubling probability on the reachable half. Exact total variation distance is `(2^520 - 1)/(2^521 - 3) > 1/2` unconditionally and `1/2 - O(2^-260)` on Euler-valid curves—over `2^24` times `2^-25`. The note mistook pointwise `L_inf` difference (`~2^-521`) for distributional bias.

### Why it matters

Pinned P-521 parameters (`src/crypto/p521.cpp` lines 94-112) and Schnorr verification (`doc/p2mr-pqc.md` lines 167-178) are unaffected. However, readers relying on the note would wrongly treat 520-bit `c` truncation as uniform over `F_p` within `2^-520` rather than a `50%` support-halving restriction (`TVD ~ 1/2`), and would miscompute `j(c)` by 4x.

## FND-100150 — The 37.56-bit null-result overstates that no algebraic flaw is plantable

- Severity: **informational** · Reviews: 2
- Full record: [FND-100150](https://shrincs.review/findings/FND-100150/)

Question asked 37.6 bits vs ~256-bit CM or twist-weakening. Write-up titles cannot plant a flaw. Independent: log2(584)+log2(347155200)=37.5608 MATCH. Write-up's own 2^7.9 smooth-twist density is 29.66 bits inside the budget. LiftX of named b is a verifier check. No srand48. No SHA-1. No SEA.

### What is happening

This is not about the hash-based signature scheme. Using the write-up's own 7.9-bit inverse density, 37.56 minus 7.9 leaves about 30 bits of expected hits, so that smooth-twist class sits inside the budget. Even-Y lift returning empty when the named cubic is a non-residue rejects twist points of the selected constant. It does not change how often a different Euler-valid constant would have a smooth twist. The 256-bit complex-multiplication comparison remains far above 37.56 bits.

### Why it matters

A reader of the title would treat twist-weakening as unreachable in the 1990-2000 seed search, while the same write-up's density row places that class inside the budget. Named curve bytes are unchanged.
