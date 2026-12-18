# Recorded evidence — Add P-521 Schnorr tests that exercise r field-element decoding

Question: Should the P-521 test suite include cases that fail if the decoded value of r in VerifySchnorr is ignored after the r < p range check?

## FND-094171 — P-521 test suite does not catch ignored value bits in FeFromBytes(r) because VerifySchnorr discards the result

- Severity: **informational** · Reviews: 3
- Full record: [FND-094171](https://shrincs.review/findings/FND-094171/)

Confirmed misalignment on GRV-062393: VerifySchnorr (p521.cpp:467) discards FeFromBytes(r_bytes) after its boolean r<p guard while TaggedChallenge (469) and equality (493) use raw r_bytes. Clearing any r value bit 0..520 in that guard still passes 64/64 vectors and 132/132 L37 mutations.

### What is happening

This is a test-coverage discrepancy, not a consensus defect in the shipped verifier. Schnorr verification discards the decoded field element for r after using it solely as a boolean range check below the field prime, while both the challenge hash and the final equality check read raw r bytes directly. Clearing any r value bit keeps every valid r below the prime, passes all 34 valid rows, still rejects all 30 invalid rows (including r equal to the prime via the final canonical byte check), and still rejects all single-byte mutation checks.

### Why it matters

Ignored r value bits are an additional regression-coverage gap beyond top padding bits if r decoding is refactored. The shipped verifier itself remains correct.
