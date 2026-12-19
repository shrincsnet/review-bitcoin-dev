# Reproduction — Correct Pollard-rho comparison and scaling figures for P-521

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-104628
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-105444
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105444
- `src/crypto/p521.cpp:95-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N (NIST P-521 parameters)`) — FND-105086
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (even-Y R, SHA-512 challenge, verification equation)`) — FND-105086

## Suggested fix for FND-104628

Replace the rounded four-point-five-bit (twenty-two point six) and inconsistent twenty-point-zero-five figures with the exact four-point-seven-nine-two-bit (twenty-seven point seven zero) gap computed from the actual Brainpool P512r1 order.

## Suggested fix for FND-105444

Replace sqrt(2)*sqrt((n+1)/n) and "sqrt(2) + O(2^-521)" with sqrt(2)*sqrt(n/(n+1)) = sqrt(2) - O(2^-521), and replace "0.5 bits plus a tiny positive correction" with "0.5 bits minus a tiny correction".

## Suggested fix for FND-105086

State the `O(1)` ECDSA/Schnorr same-nonce key-recovery equation, fix multi-target `Q` signs to subtract log terms (removing the inverted crossover), and correct Decaf448 rho to `2^222.83`.
