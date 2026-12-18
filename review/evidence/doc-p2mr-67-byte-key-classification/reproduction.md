# Reproduction — Document how 67-byte SEC1 keys are classified in P2MR CHECKSIG

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`
- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:454-461` (`IsValidPubKey / VerifySchnorr size == 66`) — FND-089048
- `src/script/interpreter.cpp:394-452` (`GetP2MRKeyType / EvalChecksigP2MR`) — FND-089048
- `src/script/interpreter.h:264-308` (`P2MR PQC types 0x01/0x03/0x07; ECC sizes 66/98`) — FND-089048
- `doc/p2mr-pqc.md:87-97` (`type 0x02 unknown; nonempty signature succeeds`) — FND-089048

## Suggested fix for FND-089048

Record that the sixty-six-byte check is the verifier entry point, and that a sixty-seven-byte compressed key at the script layer is an unknown or wrong-size public key, not an argument to that verifier.
