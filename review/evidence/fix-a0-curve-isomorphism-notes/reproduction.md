# Reproduction — Correct isomorphism and torsion notes for the a = 0 curve family

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105226
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105243
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (P-521 curve parameters over p = 2^521 - 1)`) — FND-105243
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105246
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (P-521 curve parameters over p = 2^521 - 1)`) — FND-105246

## Suggested fix for FND-105226

Evaluate the isomorphism condition on y^2 = x^3 + b (a = 0) and confirm that the 6 sextic-residue cosets are the exact 6 F_p-isomorphism classes over F_{2^521 - 1}.

## Suggested fix for FND-105243

Evaluate the scaling law on `y^2 = x^3 + b` (`a = 0`), confirm that `(x, y) -> (4x, 8y)` is an isomorphism for all three pairs with `j = 0`, and remove the `A = -3` constraint.

## Suggested fix for FND-105246

State that `b = u^6` and `p = 1 (mod 3)` force rational `3`-torsion and full `2`-torsion (`12 | #E_1458`), and fix line 31 from `y^2 = x^3 - 3x + 1` to `y^2 = x^3 + 1`.
