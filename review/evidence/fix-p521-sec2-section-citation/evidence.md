# Recorded evidence — Cite SEC 2 section 2.6.1 (secp521r1) instead of 2.5.1 for P-521

Question: Should the P-521 references cite SEC 2 v2.0 section 2.6.1 (secp521r1) and NIST SP 800-186 section 3.2.1.5 rather than section 2.5.1, which defines secp384r1?

## FND-090459 — Three P-521 graph nodes cite SEC 2 v2.0 section 2.5.1 (secp384r1) instead of section 2.6.1 (secp521r1)

- Severity: **informational** · Reviews: 3
- Full record: [FND-090459](https://shrincs.review/findings/FND-090459/)

All six P-521 parameters in src/crypto/p521.cpp match NIST SP 800-186 §3.2.1.5 and SEC 2 v2.0 §2.6.1 bit-for-bit (FIPS 186-5 delegates curve tables to SP 800-186), but three P-521 graph nodes wrongly cite SEC 2 v2.0 §2.5.1, which defines secp384r1 (P-384).

### What is happening

This finding is about a repeated standards-citation error in those three P-521 reference documents, not about SHRINCS or any error in the node's curve parameters. All six P-521 parameters (p, a, b, n, Gx, Gy) in src/crypto/p521.cpp match NIST SP 800-186 section 3.2.1.5 and SEC 2 v2.0 section 2.6.1 bit-for-bit (FIPS 186-5 itself omits curve tables and delegates them to SP 800-186). In Certicom SEC 2 Version 2.0 (January 2010), section 2.5.1 defines secp384r1 (NIST P-384, a 384-bit / 48-byte curve), whereas secp521r1 (NIST P-521, a 521-bit / 66-byte curve) is section 2.6.1 (and was section 2.9.1 in SEC 2 Version 1.0). The node comments are right; all three P-521 reference documents cite the wrong curve section.

### Why it matters

Reviewers checking SEC 2 v2.0 section 2.5.1 land on P-384 rather than P-521, and the conflict against src/crypto/p521.cpp line 94 already triggered false suspicion that the node's comment was stale. The deployed node parameters and code are unaffected.
