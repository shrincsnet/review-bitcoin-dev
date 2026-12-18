# Reproduction — Correct P-521 group-order factorizations and Cheon cost figures

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`CURVE_N (NIST P-521 prime order n)`) — FND-098301
- `src/crypto/p521.cpp:94-112` (`CURVE_N (521-bit P-521 prime order n)`) — FND-098304
- `src/crypto/p521.cpp:454-494` (`IsValidPubKey, VerifySchnorr (no auxiliary-input oracle)`) — FND-098304
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-098304
- `src/crypto/p521.cpp:94-112` (`secp521r1 is y^2=x^3-3x+b over p=2^521-1 with prime order n`) — FND-099090
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-095430
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-099032
- `src/crypto/p521.cpp:304-308` (`Inverse`) — FND-099032

## Suggested fix for FND-098301

Report 2^195.260 operations (-65.240 bits) at the known 130.48-bit product divisor as the Cheon bound over divisors of order minus one, restrict 2^250.704 to divisors of 790,328 alone, and retain the no-oracle caveat for P-521 Schnorr.

## Suggested fix for FND-098304

Update the conditional Cheon minima to 2^195.260 bits (order minus one) and 2^243.891 / 2^174.589 / 2^134.752 bits (order plus one), withdraw the 471-bit primality question, and keep the no-oracle caveat.

## Suggested fix for FND-099090

Record that the four-hundred-fourteen-bit leftover is the product of the published one-hundred-forty-five-bit and two-hundred-seventy-bit factors, and that the global minimum of that cost over all two hundred eighty-eight divisors is two to the one hundred seventy-four and six tenths.

## Suggested fix for FND-095430

Replace the pending-ECM conclusion and follow-up with the existing complete four-prime factorization of `C_513` and its deterministic primality proof, noting that no 30-digit prime divisor exists.

## Suggested fix for FND-099032

Replace 257 with 262 wherever the record attributes a leading-ones count to n or n-2, and keep the correct 519 figure for p-2.
