# Reproduction — Add P-521 Schnorr boundary tests for r, s and e and document the r range

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`
- `src/crypto/p521.cpp`
- `src/test/data/p521_schnorr_vectors.json`
- `src/test/p521_tests.cpp`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521, fail if r >= p`) — FND-086039
- `src/crypto/p521.cpp:459-494` (`p521::VerifySchnorr, FeFromBytes(r_bytes) gate at L467`) — FND-086039
- `src/test/data/p521_schnorr_vectors.json:1-450` (`64 rows, 34 valid; r = p row at L352-358`) — FND-086039
- `src/test/p521_tests.cpp:21-45` (`reference_vectors with single-bit flip loop`) — FND-086039
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521, fail if r >= p`) — FND-089351
- `src/crypto/p521.cpp:459-494` (`p521::VerifySchnorr, FeFromBytes(r_bytes) at L467`) — FND-089351
- `src/test/data/p521_schnorr_vectors.json:1-450` (`64 rows (34 valid, 30 invalid); row 52 ('r = 0')`) — FND-089351
- `src/test/p521_tests.cpp:21-52` (`reference_vectors flip loop and pubkey_validity x = 0 check`) — FND-089351
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521, fail if r >= p or s >= n`) — FND-089416
- `src/crypto/p521.cpp:459-494` (`p521::VerifySchnorr, lexicographical_compare(s_bytes, CURVE_N) at L468`) — FND-089416
- `src/test/data/p521_schnorr_vectors.json:345-351` (`64 rows (34 valid, 30 invalid); row 49 ('s = 0') at L345-351`) — FND-089416
- `src/test/p521_tests.cpp:21-45` (`reference_vectors single-bit flip loop`) — FND-089416
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521; e = int(hash(r || P || m)), R = s*G - e*P`) — FND-089853
- `src/crypto/p521.cpp:459-494` (`p521::VerifySchnorr TaggedChallenge and Shamir loop at L469-488`) — FND-089853
- `src/test/data/p521_schnorr_vectors.json:1-450` (`64 rows; min challenge e is 505 bits at row 39; 0 rows have e = 0`) — FND-089853
- `src/test/p521_tests.cpp:21-45` (`reference_vectors single-bit flip loop (4,488 flips, 0 with e = 0)`) — FND-089853

## Suggested fix for FND-086039

Not a new accepting vector: generating one is infeasible. Instead,
state the gap where the vectors are described, and test the field-range
predicate directly at `n`, `p - 1` and `p` so the bound itself, not a
signature, is pinned.

## Suggested fix for FND-089351

Document in doc/p2mr-pqc.md that 0 <= r < p permits r = 0 on P-521, clarify row 52's comment that it tests a wrong r rather than r = 0 rejection, and add a unit test exercising FeFromBytes(0) in the verification path.

## Suggested fix for FND-089416

Add a unit test in `p521_tests.cpp` using a challenge-injected helper on `(P, R = -e*P, e, s = 0)` with even `R.y` as valid, and `s = n` on the same `(P, R, e)` as invalid.

## Suggested fix for FND-089853

Add a unit test in `p521_tests.cpp` calling a challenge-parameterized helper with `e = 0`, `s = 1`, and `r = G_x` (since `G_y` is even) to assert `R = s*G` verifies for any valid public key `P`.
