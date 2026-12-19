# Reproduction — Correct P-521 twist factorization records and the residual-security claim

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`the field prime and CURVE_N`) — FND-099289
- `src/crypto/p521.cpp:420-431` (`LiftX y^2 = x^3 - 3x + b`) — FND-099289
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-099289
- `src/crypto/p521.cpp:94-112` (`CURVE_N and the secp521r1 domain parameters`) — FND-101995
- `src/crypto/p521.cpp:94-112` (`CURVE_N and the field prime 2^521 - 1`) — FND-102339
- `src/crypto/p521.cpp:94-112` (`P-521 field prime and CURVE_N`) — FND-093508

## Suggested fix for FND-099289

Record that the 490-bit leftover is the 30-bit prime times the 461-bit prime from the earlier complete factorisation, and that further factoring is not required to name the large twist prime.

## Suggested fix for FND-101995

Replace `1,551,182,780,695,629,035` by `1,551,184,646,225,159,645` in both records.

## Suggested fix for FND-102339

Replace the three wrapped lines with the 139-digit cofactor recomputed below from the pinned order, and keep the
structural sentence as it stands, since the factors, the bit lengths and the derived work level in the same record
are all correct for that value. A reader can then check the printing in one step, by multiplying the five factors
back into the twist order, which is the check the printed digits currently fail.

## Suggested fix for FND-093508

Withdraw the universal security sentence. State that discrete-log work depends on the largest prime factor of the residual, and give a lower bound only after establishing that factor. Keep the actual finite-window enumeration open rather than presenting the model as a per-curve answer.
