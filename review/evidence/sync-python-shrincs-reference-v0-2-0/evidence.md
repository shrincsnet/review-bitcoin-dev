# Recorded evidence — Sync Python SHRINCS test reference with spec v0.2.0 and C++ behavior

Question: Should the test-framework Python SHRINCS reference reject depth-zero FXMSS trees and over-255-byte contexts the same way shrincs.cpp does?

## FND-242509 — Node test Python SHRINCS reference accepts depth-zero trees and crashes on overlong contexts

- Severity: **informational** · Reviews: 3
- Full record: [FND-242509](https://shrincs.review/findings/FND-242509/)

In bitcoin-dev (d8b78453), test/functional/test_framework/crypto/shrincs.py accepts depth-0 FXMSS trees, omits len(ctx)>255 guards (raising OverflowError), and feeds 3 depth-0 vectors in shrincs_vectors.json, diverging from BIP v0.2.0 and shrincs.cpp.

### What is happening

The node's C++ verifier matches the specification, but its test-only Python reference (copied from an earlier draft) and JSON vectors diverge in three ways: (1) key generation, the test key wrapper, and signing accept depth-zero structures and emit 5,777-byte stateless signatures instead of rejecting them; (2) entries 21, 22, and 23 store valid stateless signatures from a forbidden balanced depth-zero key; and (3) signing and verification omit the 255-byte context check, raising an unhandled overflow error on contexts of 256 or more bytes (for any valid tree structure when signing, and for a 48-byte public key with any stateless-indicator or structurally valid stateful signature when verifying), diverging from both the specification and the node's own C++ verifier.

### Why it matters

Production C++ consensus verification is unaffected. However, the drift leaves three specification-forbidden depth-zero vectors in the corpus and breaks differential tests against the C++ verifier on depth-zero rejection and overlong contexts.
