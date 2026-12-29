# Recorded evidence — Fill P-521 Schnorr vector gaps: order bytes, lenient key parsing and LiftX parity

Question: Do the P-521 tests catch wrong order comparisons, lenient public key parsing, and wrong LiftX parity?

## FND-166351 — P-521 s < n range tests leave the order's interior bytes untested

- Severity: **informational** · Reviews: 4
- Full record: [FND-166351](https://shrincs.review/findings/FND-166351/)

Every scalar the shipped P-521 tests put through the s < n compare first differs from the order at byte 0 or 1, or once at byte 2; no test reaches bytes 3 to 65, and only byte 0 is exercised in both directions.

### What is happening

No shipped test scalar keeps the order's prefix equal and first differs inside the order. Of the 52 vector rows reaching the compare, 17 differ below at byte 0 and 33 below at byte 1; row 47 differs above at byte 0 and row 48 equals n. Of the 2,244 scalar-half edits, 34 rise above n at byte 0, one (vector 18) reaches byte 2, and the rest differ below at byte 0 or 1. Nothing first differs at bytes 3 to 65.

### Why it matters

The compare is correct today; this is regression coverage only. The 33 non-final positions where a one-byte change can cross the order are covered only at byte 0, in both directions; bytes 33 to 64 have no case, and bytes 1 and 2 only below-order values.

## FND-156353 — P-521 Schnorr vector rows 'public key = p' and 'public key + 2^521' are also rejected by lenient key parsers

- Severity: **informational** · Reviews: 3
- Full record: [FND-156353](https://shrincs.review/findings/FND-156353/)

Rows 'public key = p' and 'public key + 2^521' in the node's P-521 Schnorr vectors reuse a signature made for another key, so parsers that check only the first byte, mask to 521 bits or reduce mod p also reject them and pass the file.

### What is happening

This is about the SHRINCSNET node's P-521 test vectors, not SHRINCS itself. Both rows reuse the message and
signature that were made for a different, valid key. A verifier that accepts these key strings by checking only the
first byte, by masking to 521 bits, or by reducing mod p still rejects the row, because the signature does not match
the key it parses. So such a verifier passes the whole file.

### Why it matters

Other implementers use this file to check their verifier. The rows look like coverage for the x < p rule but cannot
fail a lenient parser, which is exactly the shortcut the rows appear to rule out. The node itself is correct.

## FND-163367 — No shipped P-521 test compares the Y that LiftX returns; a wrong parity at x = 0 passes every test

- Severity: **informational** · Reviews: 3
- Full record: [FND-163367](https://shrincs.review/findings/FND-163367/)

At bitcoin-dev d8b78453 the P-521 tests assert only VerifySchnorr/IsValidPubKey booleans; no test can read a Y, the fixture has no Y field, and x = 0 is in no signature vector. A LiftX returning the odd root at one special x would pass every shipped test; the Y is pinned only in review records.

### What is happening

No shipped test compares the Y LiftX computes with the Python reference's lift_x or with any expected constant, though the vectors came from that reference. Parity is exercised only where a signature check runs: the 19 well-formed vector keys and a few functional-test keys. Acceptance and count assertions are parity-insensitive, since both roots succeed and count the same. x = 0 is in no signature vector, and a positive one cannot exist there.

### Why it matters

The shipped code is correct - b^((p+1)/4) mod p is even and equals the reference's lift_x at x = 0 - so this is regression protection only, and a parity error at any vector-covered x fails closed. It still leaves the even-Y requirement untested directly.
