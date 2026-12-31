# Recorded evidence — Add 32-byte key test vectors to the P2MR post-quantum leaf tests

Question: Should the P2MR tests include 32-byte keys in 0xc2 leaves so that an implementation that wrongly dispatches them to BIP 340 Schnorr fails?

## FND-337245 — No 32-byte key in a PQC 0xc2 leaf lets a BIP 340 branch pass all tests

- Severity: **informational** · Reviews: 3
- Full record: [FND-337245](https://shrincs.review/findings/FND-337245/)

Every 0xc2 script vector, hybrid vector, unit test and functional-tree leaf lacks a 32-byte key. A node that dispatches 32-byte keys in the PQC leaf to BIP 340 Schnorr, as tapscript does, passes all existing tests while changing results the specification fixes.

### What is happening

This is a test-suite gap in the node implementation. No 32-byte public key appears in a post-quantum leaf across script vectors, hybrid vectors, unit tests and the functional tree, though the elliptic-curve leaf tests a 32-byte unknown key. Existing cases cover wrong-size known types at 48, 116, 146 and 148 bytes and unknown types at 33 and 147, never 32. A node that kept BIP 340 verification for 32-byte keys in the post-quantum leaf would pass every existing test while changing validity.

### Why it matters

Implementers get no check that a 32-byte x-only Schnorr key is not treated as a known key in the post-quantum leaf. A copied tapscript branch (src/script/interpreter.cpp, lines 479-482) verifying 32-byte keys as BIP 340 would accept that signature or refuse a one-byte upgradable signature under consensus, and fail the required standardness result, while no test notices.
