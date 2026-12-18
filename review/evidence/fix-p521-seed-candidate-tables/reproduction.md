# Reproduction — Correct P-521 candidate seed survivor and cofactor tables

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:97-108` (`CURVE_B (NIST SP 800-186 P-521)`) — FND-089096
- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr curve specification`) — FND-089096
- `src/crypto/p521.cpp:97-112` (`CURVE_B, CURVE_N (NIST SP 800-186 P-521)`) — FND-089179
- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr curve specification`) — FND-089179
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-089661
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-089661
- `src/crypto/p521.cpp:97-112` (`CURVE_B, CURVE_N`) — FND-089249

## Suggested fix for FND-089096

Check that x_0^3 - 3*x_0 - b is a square before claiming 3 | #E(-b), mark E(-b_930) as 2 | #E only, and list E(-b_931), E(-b_933), and E(-b_935) as surviving.

## Suggested fix for FND-089179

Compute -b_k = p - b_k directly from the principal root b_k, update 6 | #E to {981, 984}, mark 3 | #E(-b_989), and keep only S_985.

## Suggested fix for FND-089661

Replace the 56/40/8/16 partition and 16-index worklist with the canonical negative-root partition (56 Euler failures, 40 even, 10 odd with rational 3-torsion, and 14 survivors: 133, 140, 142, 146, 153, 173, 179, 181, 182, 185, 186, 197, 206, 235).

## Suggested fix for FND-089249

Update the record to report `S_261` and `S_906` as verified `h = 16` candidates in `[2, 16]`, lower the smallest recorded cofactor from `619` to `<= 16`, and keep the `77`-candidate screen exclusion.
