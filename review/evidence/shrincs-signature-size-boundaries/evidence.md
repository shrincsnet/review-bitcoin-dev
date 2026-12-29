# Recorded evidence — Add SHRINCS signature size boundary cases for hybrid key types

Question: Should make_cases test the exact accept and reject boundaries of SHRINCS signature sizes for key types 0x01, 0x03 and 0x07?

## FND-273253 — No type 0x03 hybrid case tests a 5776- or 5778-byte SHRINCS signature

- Severity: **informational** · Reviews: 3
- Full record: [FND-273253](https://shrincs.review/findings/FND-273253/)

At PIN-R4-net-node, no type 0x03 hybrid case in feature_p2mr.py tests a 5776- or 5778-byte SHRINCS signature; the one-byte cases at L372-373 are type 0x07. Extends GRV-052649 (noted only the missing 0x03 5776 case) and, unlike GRV-113931's control-block gap, covers signature boundaries.

### What is happening

No type 0x03 hybrid test in feature_p2mr.py, lines 333-345, gives the SHRINCS signature 5776 or 5778 bytes; the one-byte cases at lines 372-373 are type 0x07. The only type 0x03 stateless case has 5777 bytes, and the long SHRINCS signature alone case leaves 5645 bytes after the 132-byte P-521 prefix. Rejection of 5776 is tested on types 0x01 and 0x07; rejection of 5778 only on type 0x07.

### Why it matters

The node subtracts 132 bytes for type 0x03 and applies the same size test as types 0x01 and 0x07. The valid 5910-byte type 0x03 case catches any off-by-one in that prefix or the shared 5777-byte limit, and the type 0x07 cases catch a widened shared upper bound. Only a separate implementation that hard-codes the type 0x03 total maximum as 5911 or its stateless minimum as 5909 would pass every existing case.

## FND-273564 — make_cases does not test the 4619-byte stateful SHRINCS signature upper bound

- Severity: **informational** · Reviews: 3
- Full record: [FND-273564](https://shrincs.review/findings/FND-273564/)

No case in feature_p2mr.py make_cases supplies a 4619- or 4620-byte SHRINCS signature for key types 0x01, 0x03 or 0x07. The type 0x01 synthetic sizes are 547 and 5000 bytes and the type 0x07 shifts surround 5777; an off-by-one at the 4619 upper bound passes all 152 cases.

### What is happening

This is about the node's P2MR functional tests, not the SHRINCS specification. The cases in test/functional/feature_p2mr.py, lines 306-386, never supply a SHRINCS signature of 4619 or 4620 bytes for key type 0x01, 0x03 or 0x07. The synthetic type 0x01 sizes are 547 and 5000 bytes (lines 325-326); the type 0x07 one-byte shifts (lines 372-373) surround the stateless size 5777; the generated valid stateful signatures reach at most 1147 bytes.

### Why it matters

The BIP text, lines 82-88 and 436-437, and the size check require this boundary. A bound changed to accept 4620 bytes or reject 4619 bytes would pass all 152 cases and their script vectors, so no existing case catches that off-by-one.
