# Reproduction — Add direct unit tests for the P2MR SignStep contract

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `src/script/sign.cpp:644-660` (`SignStep clears ret, sets whichTypeRet and returns false for P2MR`) — FND-355056
- `src/script/sign.cpp:747-819` (`ProduceSignature exposes the downstream witness and complete state`) — FND-355056
- `src/test/p2mr_tests.cpp:56-105` (`script_vectors checks Solver and VerifyScript, not SignStep's ret or missing fields`) — FND-355056
- `src/test/p2mr_tests.cpp:225-253` (`Address test checks Solver classification`) — FND-355056

## Suggested fix for FND-355056

Add a direct `SignStep` unit case asserting empty `ret`, `WITNESS_V2_P2MR`, and unchanged missing fields, including reused fields. Add bare and P2WSH `ProduceSignature` cases for the empty and one-item witness stacks. Keep the existing Solver assertions as separate coverage.
