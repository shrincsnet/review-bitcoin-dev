# Recorded evidence — Add 0xc4 ECC-leaf vectors for untested key sizes

Question: Should the 0xc4 ECC-leaf tests cover every boundary and unknown-size key length, not just 0, 32, 49, 66, 97, 98 and 99 bytes?

## FND-172822 — P2MR 0xc4 leaf tests omit 65- and 67-byte boundary keys, leaving 50..96 untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-172822](https://shrincs.review/findings/FND-172822/)

P2MR 0xc4 key sizes in all 49 ecc=true vector rows and feature_p2mr.py are {0,32,49,66,97,98,99}; no 50-65 or 67-96 key is tested. Widening the L400 66-byte check to 50..96 changes no test, but a non-empty signature on such a key hits L1902's assert, and NDEBUG first(66) reads OOB for 50-65.

### What is happening

The tests skip the neighbourhood of the 66-byte boundary. Across all 152 rows of `src/test/data/p2mr_script_vectors.json` and `test/functional/feature_p2mr.py`, 0xc4 keys are only 32, 49, 66, 97, 98 and 99 bytes, plus the rejected empty key. The 97- and 99-byte cases bracket 98; no case uses 50-65 or 67-96. Replacing the 66-byte equality check at line 400 with a 50..96 range keeps every test result while treating 65 and 67 as known.

### Why it matters

For regression coverage, yes. An assertion-enabled build reaches `CheckP2MRSignature`, whose line 1902 assertion allows only 66 or 98 bytes, so a non-empty signature with a 65- or 67-byte key aborts. With assertions off, `pubkey.first(66)` makes a 66-byte view: 50-65 bytes reads past the key in `p521::VerifySchnorr`; 67-96 bytes verifies only the first 66 bytes and ignores the rest. The interpreter is correct; no test catches the change.

## FND-179067 — No pinned 0xc4 vector uses a 1- or 2-byte ECC key, the cheapest unknown-size key

- Severity: **informational** · Reviews: 4
- Full record: [FND-179067](https://shrincs.review/findings/FND-179067/)

No pinned 0xc4 vector uses a 1- or 2-byte ECC key: the 50 0xc4 script rows, feature_p2mr.py and the hybrid fixture use only sizes 0, 32, 49, 66, 97, 98 and 99. A 1-byte key is the smallest unknown-size key and exhausts the validation-weight budget in two checks (43-byte witness, budget 93 < 100).

### What is happening

No pinned vector pushes a 1-byte or 2-byte key in a 0xc4 leaf: the 50 0xc4 rows of the script fixture use 0, 32, 49, 66, 97, 98 and 99 bytes, the functional-test key leaves (test/functional/feature_p2mr.py L248-261, L454-461) use the same sizes, and the hybrid fixture's four 0xc4 rows use 98. A two-check script with a 1-byte key (five script bytes) and a one-byte signature in a 43-byte witness stack has budget 93 against two checks costing 100, so the second check fails with the validation-weight error; a 2-byte key gives a 44-byte stack and budget 94.

### Why it matters

The test reader (src/test/p2mr_tests.cpp L61-105) compares recorded errors, so a change at the 1- or 2-byte boundary or in the weight arithmetic would pass every pinned test. The gap is informational: code and document agree, and the fixture covers 32-, 97- and 99-byte unknown keys with one check each.

## FND-273550 — No 0xc4 ECC-leaf test uses 115- or 147-byte PQC hybrid keys

- Severity: **informational** · Reviews: 3
- Full record: [FND-273550](https://shrincs.review/findings/FND-273550/)

feature_p2mr.py and p2mr_script_vectors.json test 0xc4 leaves with 0, 32, 49, 66, 97, 98 and 99-byte keys only; 115-byte 0x03 and 147-byte 0x07 keys are untested. The document states the generic unknown-size rule.

### What is happening

This is a test-coverage issue in the node implementation, not a defect in the scheme. No pinned test places a 115-byte type 0x03 hybrid key or a 147-byte type 0x07 hybrid key in a 0xc4 leaf. feature_p2mr.py, lines 248-259 and 454-460, tests only 66, 98, 97, 99, 32 and 49-byte keys; the script vectors at lines 1018-1073 repeat those sizes, and the hybrid fixture's four 0xc4 rows use only 98.

### Why it matters

The document and header require every size other than 66 or 98 to be an unknown type in the ECC leaf (doc/p2mr-pqc.md, lines 144-151; interpreter.h, lines 297-310). Existing unknown-size cases already catch a rule that rejects all other sizes. A change that treats 115 or 147 bytes as known, or rejects first bytes with the 0x02 bit set, would pass every pinned test; a case at those sizes would catch it.
