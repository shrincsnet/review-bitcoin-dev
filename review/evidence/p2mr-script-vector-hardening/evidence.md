# Recorded evidence — Add P-521 s>=n script vectors and make p2mr_tests fail cleanly on malformed rows

Question: Should the P2MR script fixtures exercise the P-521 r/s range rejection through script dispatch, and should p2mr_tests stop with a clear failure instead of SIGABRT on malformed rows?

## FND-097534 — P2MR script vectors never exercise the P-521 s >= n rejection

- Severity: **informational** · Reviews: 3
- Full record: [FND-097534](https://shrincs.review/findings/FND-097534/)

The 152-row P2MR script fixture has no correctly sliced P-521 signature with r < p and s >= n, and no exact r = p or s = n bytes. Standalone P-521 vectors cover these limits. Thus script-level signature slicing and the s-bound error path have no exact integration regression row.

### What is happening

The script fixture contains no exact `r = p` or `s = n` encoding. More
specifically, no decoded witness element has a candidate P-521 segment
with valid-range `r` and out-of-range `s`, so the script vectors never
reach the primitive `s >= n` rejection with otherwise in-range `r`.
The standalone vectors exercise that check, but they do not exercise the
script signature split, sighash handling and script error mapping around
it.

### Why it matters

A script-integration regression could accept a malformed scalar or
return the wrong error without these rows catching it. Current
verification is correct. One swapped-signature vector tests a different
out-of-range `r`, limiting the gap to exact bounds and the `s` branch.

## FND-082505 — p2mr_tests aborts with SIGABRT on malformed fixture rows because non-fatal BOOST_CHECK precedes assertions

- Severity: **informational** · Reviews: 3
- Full record: [FND-082505](https://shrincs.review/findings/FND-082505/)

In src/test/p2mr_tests.cpp (PIN-R4-net-node d8b78453), hybrid_secp256k1_vectors uses ParseHex and non-fatal BOOST_CHECK before hard asserts in ComputeP2MRMerkleRoot, SignatureHashSchnorr, base_blob<256>, and VerifySchnorr (plus txdata.Init with script_vectors). Committed rows are clean.

### What is happening

The hybrid vector test decodes hex strings with `ParseHex`, which silently returns an empty byte vector on invalid hex, and relies on non-fatal `BOOST_CHECK` statements before calling functions whose internal assertions stay enabled in every supported build. A single wrong-length control block (line 167), bad elliptic-curve key version (line 184), or malformed or wrong-length message, public key, or signature (line 201) terminates the test process with `SIGABRT` instead of failing cleanly; the message field has no prior check at all, so no failure line is printed first. Both vector tests also pass a single previous output into transaction precomputation without requiring one transaction input (lines 42, 68, and 134).

### Why it matters

Production nodes and all committed fixture rows are unaffected, and assertions cannot be compiled out. However, a corrupted or edited fixture stops the rest of the suite under `ctest`, or skips fixture teardown and cascades under default Boost signal handling.
