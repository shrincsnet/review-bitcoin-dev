# Recorded evidence — Add vectors rejecting SEC1-encoded P-521 public keys

Question: Should the P-521 Schnorr vectors and unit tests reject 67-byte compressed and 133-byte uncompressed SEC1 public keys, given that only 66-byte x-only keys are valid?

## FND-089458 — No P-521 Schnorr vector or unit test rejects 67-byte compressed or 133-byte uncompressed SEC1 public keys

- Severity: **informational** · Reviews: 2
- Full record: [FND-089458](https://shrincs.review/findings/FND-089458/)

doc/p2mr-pqc.md and p521.cpp restrict P-521 public keys to 66-byte x-only coordinates, yet no vector row or unit test passes a 67-byte compressed (0x02/0x03) or 133-byte uncompressed (0x04) SEC1 key. Row 57 starts with 0x00, so a SEC1-permissive mutant passes all 64 vectors and every unit test.

### What is happening

This finding is about the P-521 Schnorr test suite in the SHRINCSNET node, not the SHRINCS signature scheme. Standard NIST P-521 libraries serialize public keys in SEC1 format: 67-byte compressed (`0x02` or `0x03` prefix) or 133-byte uncompressed (`0x04` prefix). Yet neither `src/test/data/p521_schnorr_vectors.json` nor `src/test/p521_tests.cpp` tests rejection of a valid 67-byte or 133-byte SEC1 key. Row 57 (`"public key extended"`, 67 bytes) appends `0x00` to row 6's key and begins with `0x00`, not `0x02` or `0x03`, and `pubkey_validity` only checks lengths 66, 65, and 0.

### Why it matters

An alternate node or wallet wrapping a standard P-521 library's SEC1 decoder alongside 66-byte x-only keys passes all 64 shared vectors and every unit test silently, creating a consensus-split risk on malformed inputs. Because `p521.cpp` itself rejects non-66-byte keys, this is an informational test-coverage gap.
