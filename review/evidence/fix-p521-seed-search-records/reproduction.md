# Reproduction — Update P-521 seed-search records with already-settled prime-order results

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:97-112` (`CURVE_B, CURVE_N`) — FND-089241
- `src/crypto/p521.cpp:97-112` (`CURVE_B, CURVE_N`) — FND-089313
- `src/crypto/p521.cpp:97-112` (`P-521 CURVE_B, generator and CURVE_N`) — FND-089598
- `doc/p2mr-pqc.md:167-182` (`P-521 Schnorr verify; signing out of consensus`) — FND-089598
- `src/crypto/p521.cpp:109-112` (`CURVE_N (NIST P-521 prime order n in Hasse interval around 2^521)`) — FND-089702
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-089603

## Suggested fix for FND-089241

Cite the merged records that classify all 1,166 curves, state that the exact earlier prime-order count is zero, and drop the blocked-tool reason and the follow-up that repeats the question.

## Suggested fix for FND-089313

Cite the merged listed order, certify it on the curve as above, state that the S_1062 negative twist is composite, and drop the blocked-tool reason and the SEA follow-up.

## Suggested fix for FND-089598

Keep the 2x expected-value identity as a statement about expectation. Record the empirical counts as 1 positive-root hit and 0 negative-root hits, cite the merged both-sign point counts, and drop the claim that the count of those 584 seeds still needs Schoof-Elkies-Atkin tooling.

## Suggested fix for FND-089702

Replace `5050 / 2^521 = 2^-508.7` with the Hasse-interval MOV analysis (`~2^-250` to `~2^-242` slot ratio; Balasubramanian–Koblitz `O(B^2 / sqrt(p))`) and record that `S_0..S_1134` has 0 prime-order curves.

## Suggested fix for FND-089603

Evaluate the 192-bit and 384-bit predecessor ranges inside their own confirmed generator streams (timestamps 863966734 and 872952608) rather than searching inside the 521-bit stream.
