# Reproduction — Correct curve-search elimination counts and claims in the P-521 parameter notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:94-97` (`secp521r1 field p = 2^521-1`) — FND-096321
- `src/crypto/p521.cpp:94-97` (`secp521r1 y^2=x^3-3x+b over p=2^521-1`) — FND-096726
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-096657
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-097343
- `src/crypto/p521.cpp:94-96` (`secp521r1 curve equation y^2 = x^3 - 3x + b and field prime p = 2^521 - 1`) — FND-097666
- `src/crypto/p521.cpp:94-96` (`Field prime p = 2^521 - 1 of secp521r1`) — FND-096952
- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr field size 2^521 - 1`) — FND-096952
- `src/crypto/p521.cpp:94-96` (`secp521r1 y^2=x^3-3x+b over p=2^521-1`) — FND-098013
- `src/crypto/p521.cpp:94-96` (`secp521r1 y^2=x^3-3x+b over p=2^521-1`) — FND-097788
- `src/crypto/p521.cpp:94-112` (`CURVE_N, p = 2^521 - 1`) — FND-096077

## Suggested fix for FND-096321

Keep the two-torsion list. Move plus 153 into the three-torsion eliminations. Replace seventeen with sixteen remaining curves.

## Suggested fix for FND-096726

Report 390 of 500 eliminated and 110 remaining, and list the five complete-split three-torsion curves.

## Suggested fix for FND-096657

State the negated equation b^2 = 27/c, give the 362 count with the root census, and keep any full encoding conclusion for the separate Montgomery and cofactor checks.

## Suggested fix for FND-097343

Record the order-5 point for coefficient 888, restore the minus 3x term in the curve equation, and keep coefficient 999 and the twist cofactors as the remaining open parts.

## Suggested fix for FND-097666

Say that the six orders belong to curves with no linear term and do not decide the P-521 shape. Record the curve with constant term minus 1984 as the prime-order instance in the range, with its trace and 523-bit discriminant, and answer the question for it instead of calling it vacuous.

## Suggested fix for FND-096952

Replace the statement that the always-supersingular claim survives with the correct residue, one modulo three, and say that these curves are ordinary. Record the order-three point for coefficient 2002 as a direct counterexample, and give the six class counts for the interval instead of leaving the partition uncomputed.

## Suggested fix for FND-098013

Keep the three-way split. Drop the claim that further primes must have offset 0. Record 2^521 minus 115 as a residue-1 521-bit candidate that passes the witness test, and record 2^521 minus 3 as composite.

## Suggested fix for FND-097788

Keep the filter count 85 of 250 and that the window is short. Replace one in eighty with about one in 181 for a random odd 521-bit order. Recompute about 0.47 expected hits and empty probability about 0.62.

## Suggested fix for FND-096077

Keep the cofactor identity. Replace the 2,000 / 4,600 / 10,600 column with 4,480 for 63.2 percent, about 10,300 for 90 percent, and about 23,700 for 99.5 percent at the published default polynomial.
