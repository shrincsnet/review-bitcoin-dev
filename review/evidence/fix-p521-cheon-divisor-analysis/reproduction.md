# Reproduction — Correct divisor and factorization claims in the P-521 Cheon and twist analysis

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`secp521r1 CURVE_N`) — FND-096146
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-096146
- `src/crypto/p521.cpp:94-112` (`CURVE_N (P-521 group order)`) — FND-105350
- `src/crypto/p521.cpp:109-112` (`CURVE_N (P-521 group order)`) — FND-105362
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105362
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-105424
- `test/functional/test_framework/crypto/p521.py:16-20` (`P, B, ORDER`) — FND-105424
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105424
- `src/crypto/p521.cpp:459-494` (`VerifySchnorr`) — FND-105424
- `src/crypto/p521.cpp:94-112` (`CURVE_B; CURVE_N`) — FND-105417

## Suggested fix for FND-096146

Keep the divide-by-450 identity. Record that the cofactor is not a balanced 256-bit split. Replace the surviving 2^256.09 column with the known-divisor cost about 2^174.59 inside the named band.

## Suggested fix for FND-105350

Record the complete factorization of `n + 1`, note that `72` divisors lie in `[2^121, 2^260]`, and scope the negative answer strictly to `d <= 450` and to the absence of a Cheon oracle in Schnorr.

## Suggested fix for FND-105362

State that `gcd(C_516 - 1, n_twist + 1) = 12`, list `{2, 3, 4, 6, 12}` as common divisors transferring to `n_twist + 1`, and report the resulting `1.792`-bit full-twist Cheon reduction at `d = 12`.

## Suggested fix for FND-105424

Restrict `2^250.704` strictly to divisors of `790,328`, report `1,458,105,463` (`< 2^32`) giving `2^235.483` and the known `130.48`-bit product divisor giving `2^195.260`, and base the no-trapdoor conclusion on the absence of a Schnorr power oracle.

## Suggested fix for FND-105417

Replace the unfactored 516-bit quotient with the 461-bit largest prime factor in the twist multi-target Pollard-rho calculation, updating the twist costs to 220.61, 215.61, and 210.61 bits and the gap below the curve to 30.21 bits.
