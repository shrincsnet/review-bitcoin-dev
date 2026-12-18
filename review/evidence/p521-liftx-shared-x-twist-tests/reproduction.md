# Reproduction — Add P-521 LiftX tests for x-coordinates shared with the twist

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:420-472` (`LiftX and VerifySchnorr on E(+b): y^2 = x^3 - 3x + b (mod 2^521 - 1)`) — FND-089675

## Suggested fix for FND-089675

Report `59.428076` bits (P-521) and `1.50` bits (Ed448) for x-only joint leakage, and specify that `LiftX` rejects same-x QNR twist points while mapping shared `E(-b)` x-coordinates like `x = 4` onto `E(+b)`.
