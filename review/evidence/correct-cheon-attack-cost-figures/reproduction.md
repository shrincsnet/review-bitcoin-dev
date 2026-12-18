# Reproduction — Correct auxiliary-input attack cost figures for P-521

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_N 521-bit prime group order of P-521`) — FND-099795
- `src/crypto/p521.cpp:459-494` (`VerifySchnorr BIP 340-style public Schnorr verification`) — FND-099795
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 specification (no auxiliary oracle)`) — FND-099795
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-099603
- `src/crypto/p521.cpp:459-494` (`VerifySchnorr`) — FND-099603
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-100553
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-100382
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-100382
- `src/crypto/p521.cpp:94-112` (`P-521 field p = 2^521 - 1, CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-099788
- `src/crypto/p521.cpp:310-316` (`Sqrt modular exponentiation a^((p+1)/4) mod p`) — FND-099788
- `src/crypto/p521.cpp:420-431` (`LiftX main-curve equation check x^3 - 3x + CURVE_B`) — FND-099788
- `src/crypto/p521.cpp:454-494` (`IsValidPubKey and VerifySchnorr public verification entrypoints`) — FND-099788
- `src/crypto/p521.h:22-24` (`Verify-only public-data notice`) — FND-099788
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 specification`) — FND-099788

## Suggested fix for FND-099795

Include the known eighty-one-bit prime factor and three-hundred-ninety-one-bit cofactor and update the known auxiliary-input discrete-logarithm cost from 2^235.483230 to 2^195.259830 operations.

## Suggested fix for FND-099603

Include q2 in every Cheon divisor for n-1, restate the current bound as 2^195.26 and the hypothetical bound as about 2^131.6, and note the complete factorization rules the hypothetical factor out.

## Suggested fix for FND-100553

Include the prime factor 22,193,543 in the order-plus-one factorization, replace the 2^256.09 and at-least-255-bit Cheon claims with at most 2^243.891 operations at divisor 9,987,094,350 (noting that the 488-bit remainder is still composite), and keep the no-oracle caveat for plain Schnorr and ECDSA.

## Suggested fix for FND-100382

State that under the literal plus-one formula the global minimum is two to the one-hundred-seventy-four-point-six, so no plus-one factor overtakes the forty-digit minus-one case, and label the two-point-five-six times ten to the fifty-two crossing as specific to the symmetric variant.

## Suggested fix for FND-099788

Clarify that 60.4281 bits is only the cheap small-subgroup bound (~29,751 operations), whereas an order-461-bit-prime query reveals 460.57 bits and a full-order twist query reveals the full 521-bit scalar.
