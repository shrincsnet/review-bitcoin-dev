# Reproduction — Document option constraints and fix the CHECKSIGADD comment

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`
- `src/chainparamsbase.cpp`
- `src/script/interpreter.cpp`

## Cited source locations

- `doc/p2mr-pqc.md:222-238` (`Running a signet with it: signetblocktime=150 example with no divisibility rule`) — FND-291755
- `src/chainparams.cpp:123-133` (`ReadSigNetArgs rejects -signetblocktime values not dividing two weeks`) — FND-291755
- `src/chainparams.cpp:123-132` — FND-276037
- `doc/p2mr-pqc.md:224-233` — FND-276037
- `src/kernel/chainparams.cpp:521-522` — FND-276037
- `src/consensus/params.h:134-140` — FND-276037
- `doc/p2mr-pqc.md:244-250` — FND-271539
- `src/validation.cpp:2511-2519` — FND-271539
- `src/script/interpreter.cpp:1198-1201` (`OP_CHECKSIGADD case: comment and sigversion guard`) — FND-163282
- `src/script/interpreter.cpp:377-380` (`IsTapscriptLike includes TAPSCRIPT, P2MR_PQC, P2MR_ECC`) — FND-163282
- `src/script/interpreter.cpp:502-518` (`EvalChecksig dispatches P2MR_PQC and P2MR_ECC to EvalChecksigP2MR`) — FND-163282
- `src/script/interpreter.cpp:394-412` (`GetP2MRKeyType classifies P2MR_PQC keys by first byte and size`) — FND-163282
- `src/script/descriptor.cpp:1395-1428` (`MultiADescriptor emits 32-byte x-only keys with OP_CHECKSIG/OP_CHECKSIGADD`) — FND-163282
- `src/script/descriptor.cpp:2798-2824` (`InferMultiA and InferScript P2TR gating`) — FND-163282
- `src/script/solver.cpp:108-140` (`MatchMultiA requires first byte 32 and 32-byte key pushes`) — FND-163282
- `src/script/solver.cpp:142-216` (`Solver returns NONSTANDARD when no matcher applies`) — FND-163282

## Suggested fix for FND-291755

Add one sentence beside the example: the value must be a number of seconds dividing two weeks. The same sentence in the option's help text would cover operators who never open the document.

## Suggested fix for FND-276037

State the accepted range and whole-block rule in the option description: the value in seconds must be greater than zero, at most 1,209,600, and divide 1,209,600 evenly.

## Suggested fix for FND-271539

Add the consensus-rule warning to the `-testp2mrtripwirekey` help text, and warn in both places not to change the key on an existing data directory.

## Suggested fix for FND-163282

Change line 1200 to say `OP_CHECKSIGADD` is not available in `BASE` or `WITNESS_V0`, or that it is available in Tapscript and both P2MR leaf versions. Optionally note at `MultiADescriptor` and `MatchMultiA` that they cover 32-byte Taproot `multi_a` only.
