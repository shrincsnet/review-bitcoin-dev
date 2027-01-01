# Reproduction — Add sigop validation weight budget boundary tests for P2MR 0xc2 leaves

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `test/functional/feature_p2mr.py:238-399` (`P2MRTest.make_tree and P2MRTest.make_cases (pqc_unknown_key)`) — FND-375080
- `src/test/p2mr_tests.cpp:1-40` (`p2mr_tests unit suite (zero validation-weight tests)`) — FND-375080

## Suggested fix for FND-375080

Add two functional test cases on a `0xc2` leaf using unknown-prefix keys: one at the exact `floor((witness size + 50) / 50)` limit (passing when upgradable pubkey types are allowed) and one with an extra signature-bearing checksig (failing with the validation-weight error).
