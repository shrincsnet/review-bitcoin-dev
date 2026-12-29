# Reproduction — Fix P2MR handling in ProduceSignature, DummySignatureChecker and SignTransaction

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/psbt.cpp`

## Cited source locations

- `src/script/sign.cpp:644-660` (`SignStep`) — FND-247306
- `src/script/sign.cpp:747-815` (`ProduceSignature`) — FND-247306
- `src/rpc/rawtransaction.cpp:173-238` (`ProcessPSBT`) — FND-247306
- `src/script/solver.cpp:157-182` (`Solver`) — FND-247306
- `doc/p2mr-pqc.md:300-309` (`Limits`) — FND-247306
- `src/script/sign.cpp:638-819` (`SignStep; ProduceSignature`) — FND-286813
- `src/script/sign.cpp:855-924` (`DataFromTransaction; UpdateInput`) — FND-286813
- `src/policy/policy.h:104-145` (`MANDATORY_SCRIPT_VERIFY_FLAGS; STANDARD_SCRIPT_VERIFY_FLAGS; P2MR_SCRIPT_VERIFY_FLAGS`) — FND-286813
- `src/script/interpreter.cpp:2242-2355` (`VerifyWitnessProgram; VerifyScript`) — FND-286813
- `src/script/solver.cpp:157-182` (`Solver`) — FND-286813
- `doc/p2mr-pqc.md:300-309` (`Limits`) — FND-286813
- `src/script/sign.cpp:54-77` — FND-297270
- `src/script/sign.cpp:778-819` — FND-297270
- `src/script/sign.cpp:1027-1093` — FND-297270
- `src/script/solver.cpp:155-183` — FND-297270
- `src/script/interpreter.cpp:2067-2105` — FND-297270
- `src/script/interpreter.cpp:2175-2188` — FND-297270
- `src/script/script_error.cpp:84-85` — FND-297270
- `src/rpc/rawtransaction.cpp:734-743` — FND-297270
- `src/script/sign.cpp:944-955` (`DummySignatureChecker, DUMMY_CHECKER`) — FND-151737

## Suggested fix for FND-247306

In `ProduceSignature` (`src/script/sign.cpp`, lines 800–805), set `sigdata.witness` true for non-P2SH `WITNESS_V2_P2MR` beside `WITNESS_V1_TAPROOT`, coordinated with adding `SCRIPT_VERIFY_P2MR` in `PSBTInputSignedAndVerified` (`src/psbt.cpp`, lines 579–583) so witness-only P2MR PSBTs remain finalizable.

## Suggested fix for FND-286813

In ProduceSignature (src/script/sign.cpp, lines 800-805), set sigdata.witness to true for non-P2SH WITNESS_V2_P2MR alongside WITNESS_V1_TAPROOT so unsolved P2MR inputs keep their witness stack and trigger Missing amount when amount is omitted.

## Suggested fix for FND-297270

Use the range test at line 1071 as well, treating an amount outside MoneyRange, alongside the MAX_MONEY sentinel, as missing when the witness stack is non-empty, or reject out-of-range amounts before signing.

## Suggested fix for FND-151737

Override `CheckP521Signature` in `DummySignatureChecker` (`src/script/sign.cpp`, lines 944-955) to return `sig.size() != 0`, matching `CheckECDSASignature` and `CheckSchnorrSignature`.
