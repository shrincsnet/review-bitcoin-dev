# Recorded evidence — Add a unit-test count floor for successful SHRINCS spend vectors

Question: Should p2mr_tests.cpp enforce a minimum number of successful SHRINCS rows in the script vector file?

## FND-349270 — Unit test count floors still pass when every successful SHRINCS spend vector is removed

- Severity: **informational** · Reviews: 3
- Full record: [FND-349270](https://shrincs.review/findings/FND-349270/)

In shrincsnet/bitcoin-dev, 16 of the 46 successful rows in p2mr_script_vectors.json verify a nonempty SHRINCS signature. Deleting all 16 still passes all three minimum count checks in p2mr_tests.cpp (136>=80, 30>=25, 49>=20), so no count guards the SHRINCS-positive unit coverage.

### What is happening

This is about the test suite of shrincsnet/bitcoin-dev, not the SHRINCS scheme. Of 46 successful rows exactly 16 verify a nonempty SHRINCS signature: plain SHRINCS, hybrid with the ECC key type, hybrid adding secp256k1 and the 2 of 3 threshold leaves. The other 30 pass with no SHRINCS check: ECC leaf, inverted empty signature, unknown key type, size limit, always-true opcode or undefined leaf version. Delete those 16 and 136 rows, 30 successful spends and 49 ECC spends remain; all three minimum counts pass.

### Why it matters

Yes, as a defense of the tests, informational. The checks read like a coverage promise, yet nothing counts SHRINCS-verifying rows; the unit test is the file's only consumer and nothing re-runs the generator, so an edit that drops every successful SHRINCS spend leaves the test green. The functional test still exercises these spends, so the loss is the fast unit-level signal.
