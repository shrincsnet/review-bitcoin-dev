# Recorded evidence — Cover SHRINCS grinding counter range and guard empty signatures in shrincs_tests

Question: Should shrincs_tests include counters across the full 16-bit range and avoid reading sig[0] from an empty decoded signature?

## FND-056047 — shrincs_tests cannot tell correct counter handling from rejecting 0, rejecting >= 256, or masking bit 15

- Severity: **informational** · Reviews: 2
- Full record: [FND-056047](https://shrincs.review/findings/FND-056047/)

All 22 valid stateful vectors carry grinding counters of 1 to 207 (high byte 0x00), and the mutation loop sets only bits 1 and 2 of the counter's high byte, on copies expected to fail anyway. Verifiers that reject counter 0, reject counters >= 256, or mask with 0x7fff pass both test cases unchanged.

### What is happening

This is about the node's unit tests, not the signature scheme. Every accepted stateful vector has a counter between 1 and 207, with the high byte zero. The mutation loop reaches the counter's high byte only to set bit 1 or bit 2, on copies already expected to fail, and never touches bit 15. The malformed sweep uses all-zero signatures, rejected on other grounds by every variant. So a verifier that rejects counter 0, rejects any counter of 256 or more, or masks the counter's top bit passes the whole suite while wrongly rejecting real signatures.

### Why it matters

The pinned verifier reads the counter correctly, so nothing diverges today. It is a coverage gap: the suite would not catch a counter-range regression of the kind a one-byte or signed-type slip produces, and counter 0 alone covers about 3 percent of honest signings.

## FND-087520 — Empty or malformed vector signature triggers out-of-bounds read in signature_size test

- Severity: **informational** · Reviews: 2
- Full record: [FND-087520](https://shrincs.review/findings/FND-087520/)

At commit 52785a92, shrincs_tests.cpp::signature_size reads sig[0] via SignatureSize after ParseHex without a nonempty check. Empty or invalid signature hex yields an empty vector and out-of-bounds read (SIGSEGV in default builds); all 31 valid rows are clean.

### What is happening

At commit 52785a92f5cbfa7af4be66354b151d7717b0b38f, `ParseHex` returns an empty byte vector for an empty string or malformed hex. `signature_size` then evaluates `sig[0]` inside the boost check argument. Indexing an empty standard vector is undefined behavior; in a default unhardened C++ library build it reads a null data pointer and terminates the test process with SIGSEGV. Boost checks and assertions are compiled in, but they do not guard an expression evaluated before the check runs. This is a test-harness defect, not a production verifier defect.

### Why it matters

The failure requires a malformed, empty, or corrupted vector file. All 43 committed rows (31 valid, 12 invalid) are clean, and every valid signature is nonempty, has valid hex length, and has a first byte among ten indicators. A future bad fixture row would kill the unit-test process instead of reporting a row failure, and neither `signature_size` nor `malformed_input` tests an empty signature against `SignatureSize`.
