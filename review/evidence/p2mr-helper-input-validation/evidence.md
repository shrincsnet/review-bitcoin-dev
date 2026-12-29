# Recorded evidence — Add input validation to P2MR test-framework key and script helpers

Question: Should the P2MR test-framework helpers assert key types and lengths and leaf versions up front, so malformed inputs fail at construction instead of silently producing a different or unspendable output?

## FND-270880 — p2mr_tripwire_script accepts a wrong-length P-521 key and builds an anyone-can-spend output

- Severity: **low** · Reviews: 4
- Full record: [FND-270880](https://shrincs.review/findings/FND-270880/)

The test-framework Tripwire helper never checks that its P-521 public key is 66 bytes, unlike its sibling helpers and the node builder. A wrong-length key silently yields a normal-looking 34-byte output whose leaf anyone can spend, not the Tripwire.

### What is happening

This is not about the specification itself, but about the test
framework helper that builds the Tripwire output. It takes the key
as given, with no length check at all. A shorter or longer key
still produces a normal-looking 34-byte output, but its leaf holds
a key of unknown type, which anyone can spend with any non-empty
signature. It never matches the node Tripwire output.

### Why it matters

Only tests use this helper, and the pinned test passes a correct
key, so no deployed output is affected. The harm is a silent false
fixture: a test built on a truncated key would exercise an
anyone-can-spend output while believing it holds the Tripwire,
which can mask exactly the behaviour the Tripwire test exists to
check.

## FND-274659 — pqc_hybrid_pubkey omits the P-521 key length check its hybrid siblings make

- Severity: **low** · Reviews: 3
- Full record: [FND-274659](https://shrincs.review/findings/FND-274659/)

test/functional/test_framework/p2mr.py L115-117 joins type 0x03, the SHRINCS key and the P-521 key with no length assertions, unlike its two hybrid siblings at L120-131. A wrong-length P-521 key silently yields a 114- or 116-byte key that the node rejects as malformed.

### What is happening

This concerns the node's P2MR test helper, not SHRINCS itself. pqc_hybrid_pubkey does not assert that p521_pubkey is 66 bytes, though its siblings do. A 65-byte or 67-byte P-521 key becomes a 114-byte or 116-byte type 0x03 key with no Python error. The node classifies it as malformed and rejects it with a public-key size error (src/script/interpreter.cpp, lines 395-412 and 441-442). The SHRINCS key is also unasserted at 48 bytes.

### Why it matters

Every caller in the tree passes generated keys of 66 and 48 bytes, so no current test fails. A caller supplying a wrong-length key gets a malformed script key instead of an immediate encoding error; the size requirement holds only through callers.

## FND-279786 — p2mr_tripwire_script encodes an integer key as OP_1 instead of a 66-byte push

- Severity: **low** · Reviews: 3
- Full record: [FND-279786](https://shrincs.review/findings/FND-279786/)

p2mr_tripwire_script passes its key argument to CScript with no type or length check, so an integer such as 1 becomes the OP_1 opcode instead of a 66-byte P-521 key push, silently building a different, unspendable Tripwire output.

### What is happening

This is about the node's P2MR test helper, not SHRINCS itself. The
script builder treats an integer from 0 to 16 as a small-integer opcode
(test/functional/test_framework/script.py, lines 450-452), so passing
the integer 1 as the key silently builds a leaf holding OP_1 and
OP_CHECKSIG instead of a 66-byte key push.

### Why it matters

Only a little. The one current caller passes a generated 66-byte key,
so no test fails today. But a wrong-typed argument produces a different
output that no P-521 signature can spend and that is not recognised as
the Tripwire, instead of failing at once where the mistake was made.

## FND-275096 — p2mr_control_block accepts an odd leaf version and emits it unchanged

- Severity: **low** · Reviews: 4
- Full record: [FND-275096](https://shrincs.review/findings/FND-275096/)

p2mr_control_block builds control[0] as leaf.version | 1 without checking parity. A hand-built leaf with version 0xc5 yields byte 0xc5, which the interpreter masks to leaf version 0xc4 while p2mr_sighash hashes 0xc5. p2mr_construct rejects odd versions, but p2mr_control_block itself does not.

### What is happening

This concerns the node's test helper, not the consensus rules. p2mr_control_block does not check that leaf.version is even. A leaf built directly with version 0xc5 is accepted and produces first byte 0xc5 unchanged; the interpreter masks it with 0xfe and reads leaf version 0xc4 (src/script/interpreter.cpp, lines 2264-2285), while p2mr_sighash hashes the written 0xc5 (test/functional/test_framework/p2mr.py, line 74; script.py, line 854). Leaves built through p2mr_construct are rejected by the assertion at script.py, line 878.

### Why it matters

A test author who builds a leaf directly with an odd version gets a spend whose commitment and signature message use 0xc5 while consensus reads 0xc4. With a signature the spend fails verification; with a signature-free script it silently exercises a different leaf version than written. No caller in the pinned tree bypasses p2mr_construct today.
