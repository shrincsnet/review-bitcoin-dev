# Reproduction — Correct seed, timestamp and stream claims in the P-521 provenance notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-102456
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-102456
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-102184
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-102184
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-101156
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N of secp521r1`) — FND-101156
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-102244
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-102244
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-100339
- `src/crypto/p521.cpp:94-112` (`CURVE_B and the field prime`) — FND-100339

## Suggested fix for FND-102456

Remove the zero-reseed shared-stream claim and wrong block indices (`1934`, `2703`), replace them with the verified separate timestamps and block indices (`871002724` / `1135` for P-521, `871696354` / `1841` for P-256, `872952608` / `2687` for P-384), and evaluate each curve's timestamp freedom independently.

## Suggested fix for FND-102184

Replace the 50-seed, 2,000-step sample with the exact 65,536-step 32-bit affine jump map, report all 170 colliding cross-week pairs (87 forward, 83 backward) with explicit witnesses, and record the exact minimum cross-week discrete-log distance as 65,536.

## Suggested fix for FND-101156

State both in-window 256-bit start times. Note that uniqueness holds only under a cap on the block number, and report both orders.

## Suggested fix for FND-102244

Report pre-mask bit 520 (`H_0` bit 40) as `0` for `0x55..55` and `1` for `0xAA..AA`, distinguish 521-bit raw `c41` from 520-bit masked `c40` on `0xAA..AA`, and retain the Euler verdicts (`0x55..55` QR, `0xAA..AA` non-QR).

## Suggested fix for FND-100339

Label the pairing identity as a twist swap that keeps all 584 candidates, and report first-hit seeds under each convention separately from a half-filter waiting time.
