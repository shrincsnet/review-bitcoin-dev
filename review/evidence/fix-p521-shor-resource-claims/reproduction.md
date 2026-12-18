# Reproduction — Correct P-521 Shor qubit-ratio and Toffoli-count statements

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-96` (`Curve parameters of secp521r1, p = 2^521 - 1`) — FND-098280
- `doc/p2mr-pqc.md:167-170` (`Schnorr signatures over P-521, field size p = 2^521 - 1`) — FND-098280
- `src/crypto/p521.cpp:138-163` (`Carry; Normalize (mod 2^521 - 1 wrap and all-ones zero alias)`) — FND-098298
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (p = 2^521 - 1)`) — FND-098298
- `src/crypto/p521.cpp:94-96` (`secp521r1 field prime p = 2^521 - 1`) — FND-098411
- `doc/p2mr-pqc.md:167-170` (`Schnorr signatures over P-521: p = 2^521 - 1`) — FND-098411

## Suggested fix for FND-098280

Limit the claim to the linear formulas in the table, or add the residue-number-system circuit with its ratio 1.588. Reword the last paragraph so it no longer says that design keeps a ratio of about 2.

## Suggested fix for FND-098298

Restrict 2,082 and 4,164 to quantum or runtime-loaded quantum addends, and report exact classical-constant counts as a function of c and trailing zeros.

## Suggested fix for FND-098411

Replace the cap with the computed rotation saving: at least 24.9043 percent of the 16n^2 loop under the 4n+2 count, or 12.3803 percent under 2n. Keep the 25 percent swap share and report the 1,042-Toffoli p-r NOT term separately as 0.0240 percent.
