# Reproduction — Add witness v2 program-length boundary tests for P2MR addresses

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `doc/p2mr-pqc.md:30-39` — FND-336741
- `src/addresstype.cpp:94-101` — FND-336741
- `src/addresstype.cpp:152-155` — FND-336741
- `src/kernel/chainparams.cpp:186-192` — FND-336741
- `src/kernel/chainparams.cpp:574-580` — FND-336741
- `src/kernel/chainparams.cpp:682-688` — FND-336741
- `src/script/solver.cpp:170-181` — FND-336741
- `src/test/p2mr_tests.cpp:234-253` — FND-336741
- `src/test/p2mr_tests.cpp:267-276` — FND-336741
- `test/functional/feature_p2mr.py:489-493` — FND-336741
- `test/functional/feature_p2mr.py:563-567` — FND-336741
- `src/test/transaction_tests.cpp:1375-1382` — FND-336741
- `test/functional/test_framework/p2mr.py:110-131` — FND-336741
- `contrib/p2mr/demo.py:93-100` — FND-336741

## Suggested fix for FND-336741

Add version-2 lengths 2, 31, 33 and 40 to the unit cases, checking WITNESS_UNKNOWN and the WitnessUnknown destination round-trip, and add a full signet address vector for a 32-byte program.
