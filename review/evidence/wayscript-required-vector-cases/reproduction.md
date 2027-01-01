# Reproduction — Add missing negative-context and empty-witness cases to Wayscript test vector requirements

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/data/shrincs_vectors.json`

## Cited source locations

- `bip-wayscript.md:301-313` (`Test Vectors required categories list`) — FND-359323
- `src/test/data/p2mr_script_vectors.json:1` (`p2mr_script_vectors.json (0 ctx / bitcoin0 entries)`) — FND-359323
- `src/test/data/shrincs_vectors.json:1` (`shrincs_vectors.json ctx values (0 bitcoin0 entries)`) — FND-359323
- `bip-wayscript.md:239-241` — FND-374625
- `bip-wayscript.md:253-258` — FND-374625
- `bip-wayscript.md:301-313` — FND-374625
- `bip-waystone.md:65-69` — FND-374625
- `src/script/interpreter.cpp:1598-1697` — FND-374625
- `src/script/interpreter.cpp:2242-2257` — FND-374625
- `src/script/p2mr.cpp:45-58` — FND-374625
- `src/test/p2mr_tests.cpp:170-185` — FND-374625
- `src/script/sign.cpp:1033-1068` — FND-374625

## Suggested fix for FND-359323

Add a ninth requirement to the Test Vectors list covering valid-structure 0x40 and 0x43 signatures produced under empty, bitcoin1, and BITCOIN0 contexts that must fail verification, and include matching negative vectors in the JSON test suites.

## Suggested fix for FND-374625

Add a required case at lines 304-313 for a transaction with one empty-witness P2MR input and another input whose signature message is computed, checking the 0x00 contribution and that the message matches the same transaction after that input is populated without an annex.
