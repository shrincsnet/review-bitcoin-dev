# Recorded evidence — Add leaf-version, counter-exhaustion and hybrid-size boundary cases to the P2MR functional test

Question: Should feature_p2mr.py cover leaf versions 0x00/0x50/0xfe, the stateful-to-stateless counter boundary, and the minimum-size hybrid signature?

## FND-288057 — P2MR test tree omits leaf versions 0x00, 0x50 and 0xfe

- Severity: **informational** · Reviews: 3
- Full record: [FND-288057](https://shrincs.review/findings/FND-288057/)

The functional test's 40-leaf tree uses only 0xc0 and 0xc6 as undefined versions. Its matrix has no 0x00, 0x50 or 0xfe case, leaving the extreme masked versions and the 0x51-control versus annex distinction without a checked-in regression case.

### What is happening

This is about the node's P2MR tests, not SHRINCS itself. The tree has no leaf version `0x00`, `0x50` or `0xfe`, so the matrix has no spend with control byte `0x01`, `0x51` or `0xff`. The `0x50` case also tests a distinction absent from the others: `0x51` is the control byte, while `0x50` at the start of the last witness element marks an annex.

### Why it matters

This is an informational coverage gap. The implementation already accepts undefined versions after checking their Merkle commitments, subject to policy discouragement. Earlier experiments confirm that behavior. Nevertheless, the extreme masked values and the annex-adjacent control value could regress without any checked-in case in this tree noticing.

## FND-292767 — P2MR functional test uses 19 of the balanced depth-5 key's 32 stateful leaves, never exhausting it

- Severity: **informational** · Reviews: 4
- Full record: [FND-292767](https://shrincs.review/findings/FND-292767/)

Answer to ASK-029200: no exhaustion. The balanced depth-5 key in feature_p2mr.py signs statefully 19 times in the whole run (counters 0-18 of 32 leaves), plus twice explicitly stateless; no case reaches counter 31 or crosses to the stateless fallback at counter 32, and nothing asserts the counter.

### What is happening

This is about the test's coverage, not the signing scheme itself. Counting every stateful signature the balanced key makes in a full run gives 19, at counters 0 to 18. Its two stateless signatures are requested explicitly. No case produces the last stateful signature at counter 31 or crosses into the fallback at counter 32, and nothing checks the counter.

### Why it matters

The exhaustion boundary is the one place where this key changes behaviour, and it is untested here: a counter or fallback mistake at that edge would pass this test. There are 13 leaves of headroom, so added cases could also cross the boundary silently and turn later stateful cases stateless without any failure naming the change.

## FND-294464 — No functional test spends a hybrid key with a minimum-size 681-byte signature

- Severity: **informational** · Reviews: 3
- Full record: [FND-294464](https://shrincs.review/findings/FND-294464/)

The only type 0x03 hybrid key uses a balanced depth-5 SHRINCS key, so its valid stateful signature is 745 bytes and its stateless one 5910; the documented 681-byte minimum is never exercised, leaving the size boundary after the 132-byte P-521 subtraction untested.

### What is happening

This is about the functional test, not the signature scheme itself. A balanced depth-5 key makes 612-byte stateful signatures, so the valid hybrid signature the test spends is 745 bytes, and the stateless one is 5910 bytes. No case ever spends the documented 681-byte minimum, or anything near it.

### Why it matters

Only a little. The shared minimum-size check is partly covered through a plain SHRINCS key, where a 547-byte part is rejected. But for a hybrid key the node first subtracts the 132-byte P-521 part, and that boundary is never exercised, so an error there could reject valid minimum-size hybrid signatures while every current case still passed.
