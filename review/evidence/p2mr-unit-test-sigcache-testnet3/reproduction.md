# Reproduction — Close two unit-test gaps in p2mr_tests: signature-cache message size and testnet3 Tripwire

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `src/script/sigcache.cpp:58-75` (`ComputeEntryShrincs and ComputeEntryP521`) — FND-330192
- `src/test/p2mr_tests.cpp:217-232` (`p521_signature_cache_entry`) — FND-330192
- `src/test/p2mr_tests.cpp:109-214` (`hybrid_secp256k1_vectors, which runs the caching checker twice per vector`) — FND-330192
- `src/crypto/shrincs.cpp:351-359` (`the exact-size rule for a stateful signature`) — FND-330192
- `src/script/interpreter.cpp:1962-1975` (`CheckP2MRSignature: the chained messages of the three schemes`) — FND-330192
- `src/test/p2mr_tests.cpp:267-276` — FND-332537
- `src/kernel/chainparams.cpp:78-81` — FND-332537
- `src/kernel/chainparams.cpp:248-277` — FND-332537
- `src/script/p2mr.cpp:25-32` — FND-332537
- `src/rpc/blockchain.cpp:1624-1632` — FND-332537
- `src/addresstype.cpp:94-99` — FND-332537
- `src/script/solver.cpp:170-173` — FND-332537
- `doc/p2mr-pqc.md:30-39` — FND-332537
- `doc/p2mr-pqc.md:184-195` — FND-332537
- `src/consensus/params.h:117-120` — FND-332537
- `src/chainparams.cpp:152-166` — FND-332537

## Suggested fix for FND-330192

A case beside `p521_signature_cache_entry` that varies the split rather than the message. `evidence/added_test_case.cpp` is one: on the pinned tree it passes, 7 of 7; on the mutant it fails twice.

## Suggested fix for FND-332537

Add ChainType::TESTNET to the chain list at src/test/p2mr_tests.cpp line 271, or add an equivalent assertion that constructs ChainType::TESTNET parameters and checks p2mr_tripwire_script equals the default 34-byte script.
