# Reproduction — Correct P-521 fixed-point and MuSig2 tweak statements in the P2MR PQC doc

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:184-194` (`The Tripwire: fixed x-only P-521 key K and two <K> OP_CHECKSIG ECC leaves`) — FND-096431
- `src/script/p2mr.cpp:16-32` (`P2MR_TRIPWIRE_NUMS_KEY and GetP2MRTripwireScript`) — FND-096431
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-096431
- `src/kernel/chainparams.cpp:80-81` (`ApplyDeploymentOptions installs the default p2mr_tripwire_script`) — FND-096431
- `doc/p2mr-pqc.md:42-42` (`P2MR has no internal key and no tweak`) — FND-096629
- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr public keys are x-only with even Y`) — FND-096629
- `test/functional/test_framework/crypto/p521.py:15-29` (`P-521 curve parameters and generator`) — FND-096629
- `test/functional/test_framework/crypto/p521.py:64-82` (`lift_x and compute_xonly_pubkey even-Y handling`) — FND-096629

## Suggested fix for FND-096431

Revise the record to say P-521 ECDH and Schnorr use one base point G, while the P2MR Tripwire fixes a second publicly hash-derived key K bound by its output script, retaining the no-trapdoor conclusion.

## Suggested fix for FND-096629

Answer for P-521: is_xonly true negates an odd-Y Q and updates the accumulator sign, while false does not. Remove the Decaf448-only reasoning and the nonexistent P2MR key-path tweak, and state that P2MR has no internal key or tweak.
