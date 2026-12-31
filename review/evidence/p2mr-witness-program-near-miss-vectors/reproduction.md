# Reproduction — Add near-miss witness-program vectors for P2MR root check

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `bip-waystone.md:63-80` (`P2MR script validation: 32-byte r and exact k_m equality before execution`) — FND-362809
- `bip-waystone.md:129-146` (`p2mr_output_script emits 0x52 0x20 followed by the 32-byte root`) — FND-362809
- `doc/p2mr-pqc.md:32-60` (`Output, address and Spending: the computed root must equal the witness program`) — FND-362809
- `src/script/interpreter.cpp:2242-2296` (`VerifyWitnessProgram: 32-byte program guard, root comparison, then leaf dispatch`) — FND-362809
- `test/functional/feature_p2mr.py:159-186` (`P2MRTest.fund and spend construct honest outputs and witness mutations`) — FND-362809
- `test/functional/feature_p2mr.py:466-480` (`No-signature OP_TRUE case and the control/script mismatch cases`) — FND-362809
- `test/functional/feature_p2mr.py:500-538` (`test_cases generates and dumps the 152 script vectors`) — FND-362809
- `src/test/data/p2mr_script_vectors.json:1-1218` (`All 152 script-vector rows; six expected root mismatches at 1147-1216`) — FND-362809
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json` (`All eight hybrid-key vectors have honest matching roots`) — FND-362809
- `src/test/p2mr_tests.cpp:61-105` (`script_vectors replays all 152 expected outcomes`) — FND-362809
- `src/test/p2mr_tests.cpp:255-287` (`Tripwire test has a positive full-root comparison only`) — FND-362809

## Suggested fix for FND-362809

Add near-miss cases based on the existing no-signature ECC OP_TRUE leaf. Change one bit in each witness-program byte, expecting "Witness program hash mismatch"; 32 cases cover every byte, or 256 every bit. Replay them in the functional test and dumped vectors.
