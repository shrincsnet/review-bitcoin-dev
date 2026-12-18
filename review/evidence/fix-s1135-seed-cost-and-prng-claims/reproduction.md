# Reproduction — Fix S_1135 seed search-cost and srand48 initialization statements

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-092230
- `doc/p2mr-pqc.md:167-178` (`P-521 parameters`) — FND-092230
- `src/crypto/p521.cpp:94-112` (`secp521r1 p = 2^521 - 1, a = -3, CURVE_B, CURVE_N`) — FND-092345
- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr parameters`) — FND-092345
- `src/crypto/p521.cpp:94-112` (`secp521r1 p = 2^521-1, CURVE_B and CURVE_N`) — FND-092981

## Suggested fix for FND-092230

Replace the 2^520 and 2^260 search-cost claims with the finite-domain cap (<= 2^160 seed evaluations / 2^162 SHA-1 calls) and random-oracle existence expectations (2^-360 preimages per target, 2^-201 colliding seed pairs).

## Suggested fix for FND-092345

Separate the random-target prior bound (`2^48 * L / 2^160` for an independent
160-bit string) from the fixed on-orbit state fraction (`L / 2^48 = 2^-37` for
aligned `L = 2^11` blocks across all `2^48` states).

## Suggested fix for FND-092981

Keep the multiplier, addend, and modulus. Initialize Xi as srand48 does: high-order 32 bits from the seed, low-order 16 bits 330E. Record the first successor 23656402014465 and the published seed after 22700 high-order eight-bit outputs.
