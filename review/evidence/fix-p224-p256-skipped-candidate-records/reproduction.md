# Reproduction — Correct skipped P-224 and P-256 candidate records

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-090269
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-101210
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-101210
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-101369
- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr verification (0xc4)`) — FND-101369

## Suggested fix for FND-090269

Withdraw the ambiguity and missing-order claims and report the exact P-256 candidate-876 twist factorization, M_crt = 3,288,967, and 21.649-bit (20.649-bit x-only) CRT leakage.

## Suggested fix for FND-101210

Replace the unknown-trace claim, undefined-comparison conclusion, and negative-trace speculation with the verified positive traces, bit densities, and Sato-Tate percentiles for candidates 777, 1485, 5736, and 7026 alongside P-521, while keeping the accurate P-521 computation.

## Suggested fix for FND-101369

Include `5881` for candidate 777 (196-bit cofactor), include `1039 * 17183` for candidate 5736 (197-bit cofactor), and fix candidate 1485's cofactor size from 215 to 211 bits while keeping the P-521 results unchanged.
