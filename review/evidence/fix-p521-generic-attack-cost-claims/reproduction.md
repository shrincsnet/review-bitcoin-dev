# Reproduction — Correct multi-target rho, lattice and SHAKE256 preimage cost claims

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-96` (`Curve parameters of secp521r1, p = 2^521 - 1`) — FND-098424
- `src/crypto/p521.cpp:109-112` (`CURVE_N, P-521 group order`) — FND-098424
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-098424
- `src/crypto/p521.cpp:109-112` (`CURVE_N (521-bit prime group order n)`) — FND-098475
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521; field size p = 2^521 - 1 and order n`) — FND-098475
- `src/crypto/p521.cpp:109-112` (`CURVE_N (521-bit P-521 prime order)`) — FND-098659
- `src/crypto/p521.cpp:433-450` (`TaggedChallenge (uses CSHA512, not SHAKE256)`) — FND-098659
- `test/functional/test_framework/crypto/p521.py:124-128` (`tagged_hash and 1024-bit nonce derivation (SHA-512, not SHAKE256)`) — FND-098659
- `doc/p2mr-pqc.md:167-182` (`Schnorr signatures over P-521 (SHA-512, not SHAKE256)`) — FND-098659

## Suggested fix for FND-098424

Relabel the table as amortized per-key batch cost or M-parallel time; state that first-of-M work stays on the single-target plateau until direct enumeration; give the first-of-M levels as 127.033267 and 260.325748 bits at M = 2^40.

## Suggested fix for FND-098475

Use the general-discrete-logarithm lattice with the residue correction, and sample or bound the Fejér offsets. Recompute the ball ratios and drop the 12 percent claim unless a valid bound supports it.

## Suggested fix for FND-098659

Replace min(output length, capacity) with min(output length, 256) (~2^256 for 512-bit and 1024-bit outputs via 4-block meet-in-the-middle) and state that both collision and preimage bounds lie ~4.3 bits below P-521 Pollard rho.
