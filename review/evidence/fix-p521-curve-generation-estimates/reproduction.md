# Reproduction — Fix curve-count and seed-search estimates in the P-521 j-invariant notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B / CURVE_N (p = 2^521 - 1)`) — FND-105333
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105333
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-105316
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105316
- `src/crypto/p521.cpp:94-100` (`secp521r1 field size and curve family`) — FND-105322

## Suggested fix for FND-105333

Use the elliptic-curve local constants 0.5895 and 0.5744, count 250 twist pairs rather than 500, and retract the under-10% modular-shift claim.

## Suggested fix for FND-105316

Keep the verified j-invariant computation, retract the 2^520 preimage work claim in favor of the <= 2^160 seed-space cap (noting arbitrary targets are generally unreachable), and drop the impossible b = 0 trial-count question.

## Suggested fix for FND-105322

Use the body’s probability of one in two to the power 520 in the summary, with an explicit uniform-output assumption. Keep the two nonzero singular coefficients in the follow-up and discuss the zero-coefficient case separately. For any proposed finite sample, report either an enumeration of its retained outputs or another certificate that the one singular value is absent.
