# Recorded evidence — Add a P-521 Schnorr test vector that rejects a zero-padded 133-byte signature

Question: Should the P-521 Schnorr tests include a 133-byte signature of the form r || 0x00 || s, so that a weakened length check in VerifySchnorr is caught?

## FND-084722 — The 133-byte signature row does not test the P-521 signature size check; a looser check still passes

- Severity: **informational** · Reviews: 3
- Full record: [FND-084722](https://shrincs.review/findings/FND-084722/)

VerifySchnorr requires exactly 132 bytes, but its tests would not notice a size check weakened to accept 133+ bytes: the 133-byte row is a valid signature plus 0x01, which the math still rejects, while r || 0x00 || s (133 bytes) of every valid row would verify.

### What is happening

This is about the SHRINCSNET node's P-521 code, not SHRINCS itself. No test would fail if that size check accepted longer signatures. The shared vectors' 133-byte row is a valid signature with one byte appended; the extra byte shifts the bytes read as s, so the signature fails anyway. Under such a check, a valid signature re-encoded as r, one zero byte, then s (133 bytes) would verify.

### Why it matters

Not for consensus today: the script interpreter gives VerifySchnorr exactly 132 bytes. It matters for anyone who relies on the shared vectors, or on VerifySchnorr directly, to catch a loosened size check, which would allow a second encoding of each signature.
