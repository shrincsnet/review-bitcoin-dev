# Recorded evidence — Extend 0xc4 ECC-leaf vectors for opcodes, hash types, off-curve keys and multisig

Question: Do the ECC-leaf vectors cover CHECKSIGVERIFY, CHECKSIGADD, empty and oversized signatures, undefined hash types, off-curve P-521 X and the multisig and OP_SUCCESS rules?

## FND-090590 — No P2MR test spends a 32-byte key in a 0xc4 leaf with OP_CHECKSIGVERIFY, OP_CHECKSIGADD or an empty signature

- Severity: **informational** · Reviews: 3
- Full record: [FND-090590](https://shrincs.review/findings/FND-090590/)

bitcoin-dev d8b78453: every test of a 32-byte key in a 0xc4 leaf uses OP_CHECKSIG with a one-byte signature (feature_p2mr.py line 459, vector row 132). No unit test, script_tests.json row or fuzz target covers OP_CHECKSIGVERIFY, OP_CHECKSIGADD, the empty signature, or 520 versus 521 signature bytes.

### What is happening

This finding is about the test suite of the SHRINCSNET node, not the SHRINCS signature scheme. Every test of a 32-byte key in a 0xc4 leaf uses `OP_CHECKSIG` with a one-byte signature: `test/functional/feature_p2mr.py`, lines 257 and 459, and row 132 of the script vectors it exports. No unit test, `script_tests.json` row or fuzz target spends such a key through `OP_CHECKSIGVERIFY` or `OP_CHECKSIGADD`, with an empty signature, or with a 520-byte or 521-byte signature.

### Why it matters

The interpreter gives the results the document describes, so no wrong result is claimed. But a later change that treated an empty signature, `OP_CHECKSIGVERIFY` or `OP_CHECKSIGADD` differently for this key, or moved the 520-byte limit for it, would pass every checked-in test. Other implementations using these vectors would not notice either.

## FND-176254 — No P2MR test spends an ECC leaf key whose P-521 X is in range but not on the curve

- Severity: **informational** · Reviews: 4
- Full record: [FND-176254](https://shrincs.review/findings/FND-176254/)

66- and 98-byte ECC leaf keys reach p521::VerifySchnorr, but no pinned P2MR spend test uses an in-range X that is not on the curve. feature_p2mr.py varies only the secp256k1 part and lengths 97/99; the script vectors' five P-521 keys are on the curve; X=3, 5, 7 appear only in p521_schnorr_vectors.

### What is happening

This is about the node's P2MR tests, not SHRINCS. No pinned P2MR test spends a 66-byte or 98-byte ECC-leaf key whose P-521 part is an X below the field size that is not on the curve. The functional test builds only a bad secp256k1 part, a 97-byte key and a 99-byte key (feature_p2mr.py, lines 217-221 and 254-256, cases 450-455). The 152 script vectors carry five P-521 keys, all on the curve; their invalid ECC-key rows use a bad secp256k1 part or an unknown length.

### Why it matters

Informational only. The check is implemented in p521::VerifySchnorr and tested at library level, so no defect is claimed. A change in the leaf path that dropped the curve check or returned a different error would not fail any pinned P2MR spend test.

## FND-277708 — No P2MR test gives a 66-byte or 98-byte ECC key a signature with an undefined non-zero hash type

- Severity: **informational** · Reviews: 3
- Full record: [FND-277708](https://shrincs.review/findings/FND-277708/)

In feature_p2mr.py the 0x03 and 0x07 hybrid keys do get an undefined non-zero hash type (0xff, lines 344 and 376), but the 66-byte and 98-byte ECC keys get only 0x00 (lines 423 and 445), and no key type gets 0x80. The node rejects all of these; the gap is in the tests.

### What is happening

This is about the bitcoin-dev node's P2MR tests, not SHRINCS itself. In test/functional/feature_p2mr.py, lines 415-466, the only invalid hash type given to a 66-byte or 98-byte key is 0x00 (lines 423 and 445). No case gives them a non-zero value outside the list. The hybrid keys 0x03 and 0x07 do get one: their "no hash type" cases (lines 344 and 376) end in 0xff. No case for any key type uses 0x80.

### Why it matters

The node is correct: one check in src/script/interpreter.cpp, line 1643, rejects these values for every key type. But the 152 spends of this test are also exported as vectors. An implementation that leaves out the check for ECC keys, or ignores the 0x80 bit in it, gives the expected error in all 152 and still accepts signatures that the node rejects.

## FND-278263 — No P2MR test runs OP_CHECKMULTISIG or an OP_SUCCESSx opcode in an ECC (0xc4) leaf

- Severity: **informational** · Reviews: 3
- Full record: [FND-278263](https://shrincs.review/findings/FND-278263/)

IsTapscriptLike gives leaf 0xc4 the tapscript OP_CHECKMULTISIG and OP_SUCCESSx rules, but no P2MR test runs either in a 0xc4 leaf: feature_p2mr.py and the JSON vectors use them only in 0xc2 leaves. Dropping 0xc4 from either check would pass all P2MR tests.

### What is happening

No test checks either rule in a 0xc4 leaf. test/functional/feature_p2mr.py builds its OP_CHECKMULTISIG leaf and
its OP_SUCCESS80 leaf with the 0xc2 version only (lines 246 and 247, cases at 412 and 413). Its fourteen ECC
leaves contain neither opcode, and neither do the 50 inputs that spend 0xc4 leaves in the JSON vectors that
the unit tests replay.

### Why it matters

Nothing is wrong at this commit. But three changes would pass every P2MR test: dropping the ECC version from
the multisig check, which loosens consensus; dropping it from the OP_SUCCESSx scan, which tightens it; and
checking for a tripped Tripwire after that scan, which would let an OP_SUCCESSx leaf be spent after the trip.
