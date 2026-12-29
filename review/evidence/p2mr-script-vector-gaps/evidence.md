# Recorded evidence — Fill P2MR script vector gaps for key types, weight, depth, hash type and signature size

Question: Should p2mr_script_vectors.json add the missing rows for error-ordering, unknown key types, the 744-byte 0x07 floor, depth boundaries, a true depth-129 negative, and hash-type-0 signed correctly?

## FND-164925 — No P2MR script vector pins validation-weight error over malformed-key error

- Severity: **informational** · Reviews: 3
- Full record: [FND-164925](https://shrincs.review/findings/FND-164925/)

The 152 JSON vectors, p2mr_tests.cpp and feature_p2mr.py never exhaust validation weight on a malformed 0x01/0x03/0x07 key. EvalChecksigP2MR debits 50 at L427 before classifying at L435; a 0xc2 pair (K=15 weight error, K=14 PUBKEY_SIZE) would pin that order.

### What is happening

No row expects `SCRIPT_ERR_TAPSCRIPT_VALIDATION_WEIGHT`, and no P2MR test pairs
a malformed `0x01`/`0x03`/`0x07` key with an exhausted budget. Moving key
classification above the debit would change the malformed-key error without
failing any test. A 0xc2 pair pins it: a depth-1 leaf with script `<0x02>
OP_CHECKSIGVERIFY` repeated K times then `<50-byte key starting 0x01>
OP_CHECKSIG` is `3K + 52` bytes. With K 39-byte dummy signatures, one 9-byte
malformed signature, the script and 33-byte control, the witness stack is 743
bytes (K=15) or 700 (K=14), budgets 793 and 750. After K passing checks the
balances are 43 and 50; the malformed check leaves -7 (weight error) or 0 then
`MALFORMED` (pubkey-size error).

### Why it matters

The diagnostic order is consensus-visible but unpinned; a refactor could swap
it silently. Validity does not change today.

## FND-205059 — No P2MR test uses a PQC-leaf key whose type byte is 0x00 or 0x08 to 0xff

- Severity: **informational** · Reviews: 3
- Full record: [FND-205059](https://shrincs.review/findings/FND-205059/)

The node treats every PQC-leaf key type byte other than 0x01, 0x03 and 0x07 as unknown. Its tests cover the unknown bytes 0x02, 0x04, 0x05 and 0x06 only; no functional test or script vector uses 0x00 or any byte from 0x08 to 0xff, so a change to how those bytes are classified would pass every test.

### What is happening

The tests cover only the unknown bytes 0x02, 0x04, 0x05 and 0x06. feature_p2mr.py uses 0x02 with a non-empty and an empty signature (lines 238, 397-398) and 0x04 to 0x06 with a non-empty one (lines 387-389). I parsed every transaction in p2mr_script_vectors.json: keys in 0xc2 leaves start with 0x01 to 0x07 only, never 0x00 or 0x08 and above. A rule that looked only at the low three bits would pass every test.

### Why it matters

The shipped switch is exact, so nothing is wrong today. But the unknown-type rule keeps the type byte free for soft forks, and a refactor that broke it for the 249 untested values would split consensus without any test failing.

## FND-274725 — No test rejects a 744-byte type 0x07 signature; the 5975-byte maximum is tested

- Severity: **informational** · Reviews: 3
- Full record: [FND-274725](https://shrincs.review/findings/FND-274725/)

The 0x07 maximum is covered: p2mr_script_vectors.json row 55 rejects 5975 bytes and rows 36-37 accept 745 and 5974. No script or hybrid vector is a 744-byte 0x07 signature; the only 744-byte row uses a 0x03 key. A 744-byte 0x07 floor off-by-one passes every vector and reports the SHRINCS error.

### What is happening

This is about one implementation's tests. src/test/data/p2mr_script_vectors.json has valid 0x07 rows at 745 and 5974 bytes and size-error rows at 5975 and 5973 bytes, but no 744-byte 0x07 row. The only 744-byte row uses a 0x03 key; the 0x07 no-hash-type row is 1066 bytes and fails on the hash type, not the size. The eight hybrid vectors have no size-error row.

### Why it matters

Every such signature is rejected, so no accepted spend changes. An implementation that checks only the documented 0x07 total range with a 744-byte floor, leaving the SHRINCS part to reject 547 bytes, passes every existing vector and reports the SHRINCS error instead of the size error at 744. Changes to the shared 548-byte floor are already caught by shorter 0x01 and stateless 0x07 rows.

## FND-140681 — Depth-129 P2MR script vector reuses a mismatched root, masking the 4097-byte control-block cap

- Severity: **informational** · Reviews: 2
- Full record: [FND-140681](https://shrincs.review/findings/FND-140681/)

In p2mr_script_vectors.json, the sole 129-hash control-block vector (4,129 bytes) spends the 40-leaf test tree whose root does not match the 129-zero-hash path. An independent implementation checking accept/reject validity still rejects it on root mismatch even if it allows depth 129.

### What is happening

This finding is not about SHRINCS itself; it concerns P2MR script test vector coverage in the SHRINCSNET node. The sole 129-hash vector in src/test/data/p2mr_script_vectors.json ("Merkle branch of 129 hashes", lines 1178-1185) replaces the control block's branch with 129 zero hashes (4,129 bytes) while spending the shared 40-leaf test tree whose committed root does not match that 129-hash path.

### Why it matters

Yes, for cross-implementation vector testing. While the node's own unit test checks exact English error strings and rejects depth 129 for size, an independent implementation checking accept/reject consensus validity against p2mr_script_vectors.json that mistakenly keeps Taproot's 4,129-byte cap (m = 129) or omits the depth cap still rejects this vector on Merkle-root mismatch and passes every vector.

## FND-141663 — 0xc2 hash-type-0 P2MR script vectors sign hash type 0x01 instead of 0x00, masking the 0x00 ban

- Severity: **informational** · Reviews: 3
- Full record: [FND-141663](https://shrincs.review/findings/FND-141663/)

In p2mr_script_vectors.json, all three PQC leaf (0xc2) hash-type-0 rejection vectors sign the 0x01 signature message and overwrite the trailing byte with 0x00, unlike the ECC leaf (0xc4) vectors which sign 0x00. Boolean accept/reject verifiers that omit the 0xc2 0x00 ban still reject all three.

### What is happening

This is about the P2MR test vectors in bitcoin-dev, not the SHRINCS specification itself. All three 0xc2 hash-type-0 vectors in src/test/data/p2mr_script_vectors.json ("SHRINCS, hash type 0", "hybrid, hash type 0", and "hybrid secp256k1, hash type 0") were signed over the signature message for hash type 0x01 and then had their last byte overwritten with 0x00. By contrast, both ECC leaf version (0xc4) hash-type-0 vectors were signed over the signature message for hash type 0x00 before appending 0x00.

### Why it matters

The signature message hashes the hash type byte and permits 0x00, so the explicit 0x00 check in src/script/interpreter.cpp (line 1939) is the only rule forbidding trailing 0x00 in leaf 0xc2. Another implementation that checks whether each spend in p2mr_script_vectors.json is valid or invalid without matching internal error strings still rejects all three 0xc2 vectors on signature mismatch even if it omits the 0x00 check.

## FND-173711 — P2MR script vectors omit depths 0, 1 and 32 for both leaf versions

- Severity: **informational** · Reviews: 3
- Full record: [FND-173711](https://shrincs.review/findings/FND-173711/)

Independent decoding of all 152 p2mr_script_vectors.json rows finds 0xc2 control paths only at depths 4, 5, 6 and invalid 129, and 0xc4 paths only at depths 5 and 6. Neither leaf version has a depth-0, depth-1 or depth-32 vector.

### What is happening

This is about the SHRINCSNET node's test vectors, not the SHRINCS scheme itself. Decoding all 152 rows shows no 0xc2 or 0xc4 leaf at depth 0, 1 or 32. The 0xc2 rows use depths 4, 5, 6 and an invalid 129; 0xc4 rows use only 5 and 6.

### Why it matters

These combinations leave the depth-zero early return, the smallest executed tree, and the depth-32 control-size case absent from the published cross-implementation matrix. Changes to the corresponding size arithmetic or dispatch could therefore preserve every recorded vector result while behaving differently on those trees.
