# Recorded evidence — Add missing test vectors for secp521r1 key G and leaf version 0xfe

Question: Should the test vector sets add a public key G row for secp521r1 Schnorr and a leaf-version 0xfe CompactSize case for P2MR?

## FND-373881 — secp521r1 Schnorr test vectors omit the public key G (secret key 1); only -G (secret key n - 1) is tested

- Severity: **informational** · Reviews: 3
- Full record: [FND-373881](https://shrincs.review/findings/FND-373881/)

test-vectors.csv has 103 rows and none with public key G (secret key 1); the only rows with x(P) = x(G) are 4, 26, 48, whose key is -G. A verifier whose affine G - P (or G + P) precomputation handles one same-X case only passes all 91 key-and-signature rows yet rejects signatures under key G.

### What is happening

This finding is about the secp521r1 Schnorr draft and its test files, not about SHRINCS itself. The suite never uses the generator as public key: test-vectors.py, lines 98-107, starts its "small secret key" rows at d = 3, and no row of test-vectors.csv or point-test-vectors.csv encodes G, secret key 1's public key. The only rows with x(P) = x(G) are 4, 26 and 48, whose key is -G (secret key n - 1). A precomputed G - P is 2G for -G but the point at infinity for G; only the first case is exercised.

### Why it matters

A verifier that precomputes G - P (or G + P) in affine coordinates and, when X coordinates match, only doubles, or only returns infinity, gets every row right, since the suite holds no key G, yet rejects signatures made with secret key 1. An unguarded version divides by zero and is caught by rows 4, 26 and 48; the half-guarded one is caught by nothing.

## FND-373265 — Node P2MR vectors miss the only reachable leaf version that CompactSize expands

- Severity: **informational** · Reviews: 2
- Full record: [FND-373265](https://shrincs.review/findings/FND-373265/)

None of 160 node vectors reaches leaf version 0xfe. A one-byte version and CompactSize give identical inputs in all 156 rows that hash a leaf. Four stop earlier. A control byte of 0xff selects 0xfe and makes the two encodings produce different roots.

### What is happening

This concerns the node’s P2MR test vectors, outside the SHRINCS signature scheme. No vector selects leaf version `0xfe`. It is the only version the node can reach for which CompactSize would use three bytes.

### Why it matters

Both encodings give the same leaf hash in all 156 cases that reach hashing. Four cases stop earlier. A change to CompactSize could therefore pass both sets of tests while changing which root the node accepts.
