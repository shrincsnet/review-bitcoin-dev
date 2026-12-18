# Reproduction — Correct P-521 Cheon, twist-leakage and collision-margin figures in docs and comments

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-089838
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-089838
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-090086
- `doc/p2mr-pqc.md:167-182` (`Schnorr signatures over P-521`) — FND-090086
- `src/crypto/p521.cpp:97-112` (`CURVE_B, CURVE_N (P-521 parameters)`) — FND-090089
- `src/crypto/p521.cpp:310-431` (`Sqrt, LiftX twist rejection`) — FND-090089
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-090066
- `test/functional/test_framework/crypto/p521.py:15-21` (`ORDER`) — FND-090066
- `doc/p2mr-pqc.md:167-183` (`Schnorr signatures over P-521`) — FND-090066

## Suggested fix for FND-089838

Replace the unresolved 471-bit cofactor with its exact complete split into the 81-bit and 391-bit primes, update the resolved-divisor complexity to 2^195.26 operations, and separate the continuous minimum of sqrt(n/d) + sqrt(d) (2^131.25 at sqrt(n)) from sqrt(n/d) + d (2^174.67 at n^(1/3)).

## Suggested fix for FND-090086

Update the P-521 resolved Cheon entry from 235.48 bits to 195.26 bits (keeping the caveat that Schnorr exposes no Cheon auxiliary powers), and correct sqrt(pi*n/4) from 259.83 bits to 260.33 bits.

## Suggested fix for FND-090089

Replace the "only modulo 35" leakage claim with the exact smooth subgroup modulus `1,551,184,646,225,159,645` (`60.43` bits) from `5 * 7 * 69,697,531 * 635,884,237`, while retaining the node's `LiftX` twist rejection note.

## Suggested fix for FND-090066

Distinguish P-521's raw 260.5-bit (260.0-bit negation) Pollard-rho margin from its conventional 256-bit security target, noting that SHA-512 collision resistance matches only the 256-bit target and remains 4.0 to 4.5 bits below the raw curve margin.
