# Recorded evidence — Add P-521 Schnorr boundary tests for r, s and e and document the r range

Question: Should the P-521 Schnorr verifier have direct unit tests that pin its accepted ranges for r (0 and p-1 vs n), s (0 and n) and the challenge e (0)?

## FND-086039 — No P-521 Schnorr vector distinguishes r < p from r < n

- Severity: **informational** · Reviews: 2
- Full record: [FND-086039](https://shrincs.review/findings/FND-086039/)

All 34 valid p521_schnorr_vectors rows have r < n, no invalid row has r in [n, p), and no single-bit flip lands there, so a verifier wrongly requiring r < n passes every vector and flip check. An accepting vector needs about 2^262.5 signer trials.

### What is happening

This finding is about the test vectors, not the verifier. None of the 34
valid rows has `r >= n`, no invalid row has `r` in `[n, p)`, and no
single-bit change of a valid signature lands `r` there either. A
verifier wrongly requiring `r < n` therefore passes every vector and
every flip check.

### Why it matters

Only as coverage. The pinned verifier enforces `r < p` correctly, and
an honest signer needs about `2^262.5` trials to land `R.x` in
`[n, p - 1]`, so no reachable consensus split follows. But the vectors
cannot catch the `r < n` mistake, and readers may assume they do.

## FND-089351 — No P-521 Schnorr vector distinguishes r >= 0 from r > 0 even though x = 0 lies on P-521

- Severity: **informational** · Reviews: 2
- Full record: [FND-089351](https://shrincs.review/findings/FND-089351/)

Both doc/p2mr-pqc.md and p521.cpp permit r = 0 in P-521 Schnorr signatures, and unlike secp256k1, x = 0 lifts to a valid prime-order even-y point on P-521. Yet all 34 valid vectors have r > 0, row 52 ('r = 0') fails the curve equation, and an r != 0 mutant passes all 64 rows and 4,488 flips.

### What is happening

This finding is about the P-521 Schnorr test vectors, not the node verifier or SHRINCS. Unlike secp256k1, where x = 0 is off-curve, on P-521 b is a square modulo p, so x = 0 lifts to a valid prime-order even-Y curve point. However, no row in src/test/data/p521_schnorr_vectors.json and none of the 4,488 single-bit flips in src/test/p521_tests.cpp distinguishes 0 <= r < p from a wrong ECDSA-style r != 0 check. The only r = 0 row (row 52) reuses row 6's key, message, and s, failing the curve equation either way, so a verifier that wrongly rejects r = 0 passes every test.

### Why it matters

An implementer porting ECDSA or secp256k1 intuition who rejects r = 0 passes the full shared test suite, even though r = 0 is consensus-valid on P-521. No live consensus split is practical because reaching R = (0, y) requires solving discrete log.

## FND-089416 — P-521 Schnorr vectors and flip tests leave s = 0 acceptance untested against an ECDSA s > 0 check

- Severity: **informational** · Reviews: 3
- Full record: [FND-089416](https://shrincs.review/findings/FND-089416/)

Both doc/p2mr-pqc.md and p521.cpp accept s = 0 in P-521 Schnorr signatures, unlike ECDSA's s > 0 rule. Yet all 34 valid vectors have s >= 2^518, row 49 ('s = 0') reuses row 6's r so it fails the curve equation either way, and an s != 0 mutant passes all 64 rows and 4,488 flips.

### What is happening

This finding is about the P-521 Schnorr test suite in the SHRINCSNET node, not the SHRINCS signature scheme. Unlike ECDSA (`0 < s < n`), P-521 Schnorr permits `s = 0`. Yet no row in `src/test/data/p521_schnorr_vectors.json` and none of the 4,488 single-bit flips in `src/test/p521_tests.cpp` distinguishes `0 <= s < n` from a wrong `0 < s < n` check. All 34 valid rows have `s >= 2^518`, and invalid row 49 (`"s = 0"`) reuses row 6's key, message, and `r`, failing the curve equation either way.

### Why it matters

An implementation copying ECDSA's `s != 0` check passes all 64 vectors and unit tests silently. Because hitting `s = 0` under SHA-512 takes about `2^522` trials, no practical consensus split is reachable, so this is an informational test-coverage gap.

## FND-089853 — P-521 Schnorr vectors and unit tests leave challenge e = 0 (R = sG) acceptance untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-089853](https://shrincs.review/findings/FND-089853/)

Both doc/p2mr-pqc.md and p521.cpp accept challenge e = 0 (yielding R = s*G, valid whenever (s*G).y is even, e.g. s = 1, r = G_x). Yet all 59 well-sized vector rows have e >= 2^504 (min 505 bits at row 39), 0/4,488 flips hit e = 0, and an e != 0 mutant passes 64/64 rows and all unit tests.

### What is happening

This finding is about the P-521 Schnorr test suite in the SHRINCSNET node, not the SHRINCS signature scheme. Neither `src/test/data/p521_schnorr_vectors.json` nor `src/test/p521_tests.cpp` tests the `e = 0` (`R = s*G`) branch. Across all 59 well-sized vector rows, the smallest challenge `e` is 505 bits (row 39), and 0 of the 4,488 single-bit flips in `reference_vectors` produce `e = 0`. A mutant verifier that rejects `e == 0` passes all 64 shared vectors and every unit test with zero mismatches.

### Why it matters

An implementation that mistakenly rejects `e = 0` (for example from an ECDSA-style non-zero scalar guard) passes the entire test suite silently. Because reaching `e = 0` under SHA-512 requires `~2^512` work, no practical consensus split is reachable, making this an informational test-coverage gap.
