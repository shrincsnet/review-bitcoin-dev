# Reproduction — Correct P-521 security-bound figures and estimator comment

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr 512-bit SHA-512 challenge and 521-bit order n`) — FND-089746
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (unreduced 512-bit SHA-512 challenge, n > 2^512)`) — FND-105375
- `src/crypto/p521.cpp:109-112` (`CURVE_N (NIST P-521 521-bit prime group order n)`) — FND-105375
- `src/crypto/p521.cpp:433-450` (`TaggedChallenge (512-bit SHA-512 challenge embedded unreduced into 66-byte Element)`) — FND-105375
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105110
- `src/crypto/p521.cpp:459-494` (`VerifySchnorr (even-Y x-only P-521 Schnorr verification)`) — FND-105110
- `doc/p2mr-pqc.md:167-170` (`P-521 field size`) — FND-105708
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-105708
- `doc/p2mr-pqc.md:167-170` (`P-521 field size`) — FND-105802
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-105802
- `src/crypto/p521.cpp:109-112` (`CURVE_N, the 521-bit group order`) — FND-087664

## Suggested fix for FND-089746

Replace `260.5 - 128 = 132.5` on line 175 with `sqrt(n / q_h) -> 196.5 bits at q_h = 2^128 (173.7 bits at q_h = t_S)`, noting the `Omega(sqrt(q_h))` loss in `t / eps`.

## Suggested fix for FND-105375

Replace the invented 2^-512/n and 2^-1024 expressions and the tightening claim with the exact positive inflation 2^-512 - 1/n = ((n - 2^512)/n) * 2^-512 (~0.998047 * 2^-512 < 512 * 2^-521), noting that this small loosening remains negligible.

## Suggested fix for FND-105110

State O(1) key recovery under same-nonce ECDSA/Schnorr reuse, fix the multi-target Q-output signs so work decreases with Q, and correct Decaf448's sqrt(pi*ell/4) cost to 2^222.826 (plain 2^223.326).

## Suggested fix for FND-105708

Replace the two statements of the bit gap with approximately 2.99 bits. The record's normalized trace already agrees with the published parameters and can be used to calculate the corrected gap. The displayed probability uses that normalized value and survives the correction.

## Suggested fix for FND-105802

State the exact bound using the discriminant and label two to the power 521 as an approximation. The lower bound is one quarter of one plus the absolute discriminant when the ring in the entry is used. Retain the field-size comparison as a description of scale.

## Suggested fix for FND-087664

Call the printed comparison the full-basis Hermite length. State the success test as the block comparison: secret scale on a block of length beta minus one, against the projected norm at index dimension minus beta. Keep the geometric series assumption as the shape model that supplies those norms.
