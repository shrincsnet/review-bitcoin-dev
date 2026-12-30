# Recorded evidence — Close two unit-test gaps in p2mr_tests: signature-cache message size and testnet3 Tripwire

Question: Should p2mr_tests.cpp gain a case that varies the key/signature split in the signature cache entry and include testnet3 in the Tripwire chain loop?

## FND-330192 — No pinned test can fail on removing the signature cache entry's message size

- Severity: **informational** · Reviews: 3
- Full record: [FND-330192](https://shrincs.review/findings/FND-330192/)

p2mr_tests.cpp L217-232 is the only pinned test whose subject is the entry's message-size commitment, and it fixes the key and signature at the P-521 sizes, so it passes either way. Removing the write makes ComputeEntryShrincs non-injective over its inputs; all 837 pinned unit cases stay green.

### What is happening

No pinned test fails when that commitment is removed. The test that names it fixes the key at 66 bytes and the signature at 132, the sizes of the P-521 path, and varies only the message, so both its checks hold under either layout. Where the size does real work is the SHRINCS path, whose signature has 255 valid sizes and whose message has three; there the suite varies the signature length alone, never the split. With the write gone, all 837 unit cases pass, and so does the functional test.

### Why it matters

Not as a live defect. The layout is injective as written, and even without the size no two spends collide, because every message begins with a signature hash committing to the key version. The cost is that the loss of injectivity is reported by nothing in the tree: one line of the cache, held in place by the callers alone.

## FND-332537 — Tripwire unit test claims every network but omits testnet3 from its chain loop

- Severity: **informational** · Reviews: 2
- Full record: [FND-332537](https://shrincs.review/findings/FND-332537/)

The default Tripwire script is P2MR on all five chain types, so getp2mrtripwireinfo emits bc1z/tb1z/bcrt1z addresses today. The unit test says 'It is the Tripwire of every network' but loops over four chain types and skips ChainType::TESTNET, so a testnet3-only regression passes existing tests.

### What is happening

This concerns the node's unit tests, not the SHRINCS scheme. The loop at src/test/p2mr_tests.cpp line 271 checks mainnet, testnet4, signet and regtest, omitting ChainType::TESTNET, the legacy testnet. It therefore never asserts that ChainType::TESTNET consensus parameters contain the default Tripwire script, even though the comment above it says the script is the Tripwire of every network.

### Why it matters

A wrong version that dropped or replaced the Tripwire script only in the ChainType::TESTNET constructor would leave every existing test passing. On that network getp2mrtripwireinfo would then report an empty script and address, and validation would not recognise a spend of the Tripwire script, contrary to the stated every-network requirement.
