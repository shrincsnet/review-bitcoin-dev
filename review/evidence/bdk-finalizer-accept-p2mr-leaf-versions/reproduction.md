# Reproduction — Accept all valid P2MR leaf versions in the miniscript PSBT finalizer

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/script/interpreter.cpp`

## Cited source locations

- `src/psbt/finalizer.rs:365-384` (`mr_spend_commitment_check`) — FND-162983
- `src/psbt/finalizer.rs:305-324` (`interpreter_check`) — FND-162983
- `src/psbt/finalizer.rs:386-410` (`interpreter_inp_check (call at L400)`) — FND-162983
- `src/psbt/finalizer.rs:513-524` (`finalize_input (keeps inputs that are already finalized)`) — FND-162983
- `src/descriptor/mr.rs:74-77` (`P2MR_LEAF_VERSION; P2MR_CONTROL_BYTE`) — FND-162983
- `src/descriptor/mr.rs:629-657` (`verify_p2mr_commitment`) — FND-162983
- `src/descriptor/mr.rs:1607-1614` (`unit test: control bytes 0xc3 and 0xc5 refused by verify_p2mr_commitment`) — FND-162983
- `src/psbt/mod.rs:703-724` (`PsbtExt::extract`) — FND-162983
- `src/script/interpreter.cpp:2243-2296` (`VerifyWitnessProgram, P2MR branch (low-bit check L2264, masked leaf version L2265, depth zero L2270-`) — FND-162983

## Suggested fix for FND-162983

Read the leaf version from the control block, accept any version whose commitment matches, and hash the script with that version. Document which versions the check accepts.
