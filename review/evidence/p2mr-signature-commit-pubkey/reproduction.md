# Reproduction — Commit to the full public key in the P2MR signature message

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/script/interpreter.cpp:1598-1697` (`SignatureHashSchnorr`) — FND-358100
- `src/script/interpreter.cpp:1872-1977` (`GenericTransactionSignatureChecker::VerifyShrincsSignature; GenericTransactionSignatureChecker::Chec`) — FND-358100
- `doc/p2mr-pqc.md:105-160` (`The PQC leaf version (0xc2) and ECC leaf version (0xc4) hybrid signature rules`) — FND-358100
- `src/crypto/p521.h:28-32` (`p521::ELEMENT_SIZE; p521::PUBKEY_SIZE; p521::SIGNATURE_SIZE`) — FND-358100
- `bip-wayscript.md:184-192` (`Sequential hash_TapCombine message chaining and verification`) — FND-358100
- `bip-wayscript.md:227-282` (`Signature message extension: whole pubkey commitment`) — FND-358100
- `bip-wayscript.md:639-648` (`Footnote [^pubkey-commitment]`) — FND-358100

## Suggested fix for FND-358100

Replace `key_version` in the P2MR signature message extension with the entire public key (including its key type byte), matching `bip-wayscript.md`, lines 237 and 279–280, and warn against sharing component keys under the `key_version`-only format.
