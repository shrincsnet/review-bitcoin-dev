# Recorded evidence — Fix curve-count and seed-search estimates in the P-521 j-invariant notes

Question: Should the notes on prime-order and twin-prime curve counts, singular-seed probability and seed-targeted j-invariants be corrected with the right local densities and seed-domain bounds?

## FND-105333 — Prime-order and twin-prime twist counts over F_{2^521-1} omit curve local factors and double-count pairs

- Severity: **informational** · Reviews: 3
- Full record: [FND-105333](https://shrincs.review/findings/FND-105333/)

A merged research note estimates 1.384 prime-order curves and 0.0051 twin-prime twist pairs in 500 curves over the P-521 field, claiming modular corrections stay under 10%. Exact elliptic-curve local densities give 0.816 prime-order curves and 0.00110 twin-prime pairs across 250 twist pairs.

### What is happening

This finding is about a merged research note on elliptic-curve prime-order heuristics, not about SHRINCS or the P-521 code. Both counts and the under-10% claim are false. Curve orders over this field are odd with probability 1/3 rather than 1/2, a 33.3% drop at prime 2 alone, and the full curve factor 0.5895 yields 0.816 expected prime-order curves, not 1.384. For twin-prime twists, 500 sign-specific curves form 250 unordered twist pairs, and the curve twin factor is 0.5744 rather than 1.3203, giving 0.00110 twin-prime pairs, not 0.0051.

### Why it matters

No consensus rule or code path is affected, and twin-prime twists remain rare. However, the benchmark for judging observed prime hits in the slice is wrong: the zero-prime Poisson chance shifts from 25.1% to 44.2%, and twin-pair expectation is overstated 4.60x.

## FND-105316 — Target-j P-521 seed search is capped by 160-bit seed domain, not 2^520 SHA-1 preimage

- Severity: **informational** · Reviews: 3
- Full record: [FND-105316](https://shrincs.review/findings/FND-105316/)

A merged P-521 j-invariant note claims targeting a desired j through S_1135 requires a 520-bit SHA-1 preimage (~2^520 work). Since c is a deterministic function of a single 160-bit seed S, exhaustive search takes at most 2^160 trials (with <= 2^160 reachable j values), not 2^520.

### What is happening

This finding is about that merged P-521 note, not SHRINCS itself. While the j-invariant value is correct, the 2^520 work factor is wrong. The FIPS 186-4 seed S is only 160 bits long, and all four SHA-1 blocks W_i = SHA1((S + i) mod 2^160) forming the 520-bit parameter c are a deterministic function of that single 160-bit seed. The image has at most 2^160 values, so exhaustive seed search takes at most 2^160 trials (never 2^520), and an arbitrary fixed target j in F_p almost surely has no seed preimage at all. Also, forcing b = 0 (j = 1728) via b^2 * c = -27 (mod p) has zero solutions since -27 != 0 (mod p).

### Why it matters

No P-521 parameter, node code, or SHRINCS rule is affected, and 2^160 trials remain infeasible. Correcting the work factor aligns the record with the actual 160-bit seed domain rather than misstating a 2^520 preimage argument.

## FND-105322 — The singular seed event has one retained value and excludes zero

- Severity: **informational** · Reviews: 3
- Full record: [FND-105322](https://shrincs.review/findings/FND-105322/)

The uniform 520-bit expansion model gives a singular-candidate probability of 2⁻⁵²⁰ per draw. The summary gives 2⁻⁵¹⁹ and a follow-up groups zero with the singular coefficients. The zero-coefficient curve is smooth.

### What is happening

This correction concerns the arithmetic and wording in the research record. The two opposite coefficients give the same coefficient square. They therefore require the same single retained expansion value. Under the uniform model for retained values, exactly one output among two to the power 520 gives the singular case. At the zero coefficient the discriminant factor is nonzero.

### Why it matters

A reader using the summary probability would double the expected number of singular candidates in the uniform model. A reader using the follow-up as a test specification would also classify the smooth zero-coefficient model as singular. The calculated probability describes the stated uniform model. A historical sample requires checking the retained values in that sample.
