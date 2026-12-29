# Reproduction — Add unit tests for p2mr activation height parsing and addr() inference inside sh()

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/descriptor_tests.cpp`

## Cited source locations

- `src/chainparams.cpp:26-46` — FND-270849
- `src/kernel/chainparams.cpp:100-101` — FND-270849
- `src/consensus/params.h:113-120` — FND-270849
- `src/deploymentinfo.cpp:38-54` — FND-270849
- `src/test/p2mr_tests.cpp:255-287` — FND-270849
- `test/functional/feature_p2mr.py:146-157` — FND-270849
- `test/functional/feature_p2mr.py:484-488` — FND-270849
- `src/script/descriptor.cpp:2943-2951` (`InferScript top-level-only comment, non-TOP guard and AddressDescriptor fallback`) — FND-310966
- `src/script/descriptor.cpp:2869-2876` (`InferScript SCRIPTHASH recursion in P2SH context and conditional SHDescriptor construction`) — FND-310966
- `src/script/descriptor.cpp:2557-2560` (`ParseScript rejection of addr() outside top-level context`) — FND-310966
- `src/addresstype.cpp:94-99` (`ExtractDestination WITNESS_V2_P2MR mapping to WitnessUnknown`) — FND-310966
- `src/test/p2mr_tests.cpp:234-249` (`p2mr_tests address and round-trip test`) — FND-310966

## Suggested fix for FND-270849

Add a unit test beside the existing chain-parameter case that builds parameters with -testactivationheight=p2mr@<height> and asserts consensus.P2MRHeight. Also assert startup exceptions for the upper bound, a negative height, and a misspelled or uppercase name.

## Suggested fix for FND-310966

Add a unit test in `src/test/descriptor_tests.cpp` that infers a descriptor for P2SH wrapping `OP_2` plus a 32-byte program with the redeemScript in the provider, checks that its string starts with `addr(` and not `sh(addr(`, and checks that `Parse()` accepts the checksummed string.
