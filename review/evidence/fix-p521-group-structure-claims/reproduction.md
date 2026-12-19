# Reproduction — Correct P-521 group-order, twist and torsion statements in docs

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-103082
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-103082
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-103776
- `src/crypto/p521.cpp:94-112` (`CURVE_B and CURVE_N of secp521r1, p = 2^521 - 1`) — FND-104108
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521: field size 2^521 - 1 and order n`) — FND-104108
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (p = 2^521 - 1, a = -3)`) — FND-104608
- `src/crypto/p521.cpp:95-112` (`CURVE_B and CURVE_N (NIST P-521 curve parameter b and prime order n)`) — FND-103885
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (field size p = 2^521 - 1 and order n)`) — FND-103885
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-103389
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-103389
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-103659

## Suggested fix for FND-103082

Compute `t = p + 1 - CURVE_N` directly from pinned `p = 2^521 - 1` and `CURVE_N`, report `p mod 11 = 1`, `n mod 11 = 1`, and `t mod 11 = 1`, flip the verdict to "Yes", and note the `~1/11` baseline coincidence rate.

## Suggested fix for FND-103776

Restrict the invariance claim to the quadratic-residue equation and the curve invariant, and state explicitly that negating the constant moves to the quadratic twist whose group order is generally not prime (for the pinned curve, divisible by thirty-five).

## Suggested fix for FND-104108

Correct the full 5-torsion field degree to 5, retain k_7 = 6, and distinguish the cyclic rational subgroups of orders 5 and 7 from the full torsion groups. State that full 35-torsion has degree lcm(5, 6) = 30 if mentioned.

## Suggested fix for FND-104608

Restate line 24 as a statement about roots: 438 candidates have an F_p root of psi_3 on both
signs, giving 3 | #E(+b) for 204 of them and 3 | #E(-b) for the other 234. Every count stays as it is; line 25 is already worded in roots.

## Suggested fix for FND-103885

Qualify `Res_{F_{p^m}/F_p}(E_{F_{p^m}}) ~ E^m` to hold only over `F_{p^m}` (or `F_p-bar`), and state the true `F_p`-isogeny splitting from `T^(2m) - t_m*T^m + p^m` (`E x E'` for `m = 2`, `E x E' x C_2` for `m = 4`).

## Suggested fix for FND-103389

Remove the false equivalence, fix the division-polynomial degree to six, and record zero four-torsion curves across all ten seeds.

## Suggested fix for FND-103659

Replace the discriminant shortcut with a cubic greatest-common-divisor test, apply the full 19-term 5-division polynomial with a y-coordinate square check, set S_4 to none and S_8 and S_14 to 2 (seven at 2, zero at 3 or 5, three survivors: S_1, S_4, S_15), and correct the counts.
