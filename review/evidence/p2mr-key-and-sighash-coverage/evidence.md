# Recorded evidence — Add P-521 zero-X key and plain SIGHASH_SINGLE cases to the P2MR functional test

Question: Should feature_p2mr.py include a P-521 key with an all-zero X coordinate and plain SIGHASH_SINGLE cases for every key type?

## FND-341178 — P2MR functional tree places no P-521 key with an all-zero X coordinate in any leaf

- Severity: **informational** · Reviews: 3
- Full record: [FND-341178](https://shrincs.review/findings/FND-341178/)

Answer to ASK-035670: no. make_tree (feature_p2mr.py L211-266) embeds only p521_pubkey1 and p521_pubkey2 (L205-206), both with non-zero X; x=0 is a valid on-curve point the node's LiftX accepts (p521.cpp L319-332, L420-433), so a verifier that rejected it would pass every P2MR test.

### What is happening

Neither seeded key has an all-zero X coordinate: both are non-zero 66-byte
values. Zero is a valid X coordinate on this curve, and the node's own
verifier accepts a P-521 key with that coordinate, so a test that exercised
one would be meaningful. No leaf in the tree places an all-zero P-521 key in
its public-key position.

### Why it matters

Only a little. A verifier that rejected the all-zero X coordinate, treating
it as invalid, empty or infinity, would pass every P2MR test in the suite
while disagreeing with the node on such a key. The node's verifier itself
decodes the coordinate correctly, so this is a coverage gap, not a
consensus difference; the wrong-implementation risk is confined to
reimplementations.

## FND-347156 — feature_p2mr.py has no valid case with plain SIGHASH_SINGLE for any P2MR key type

- Severity: **informational** · Reviews: 3
- Full record: [FND-347156](https://shrincs.review/findings/FND-347156/)

The functional test signs SINGLE only as SINGLE|ANYONECANPAY (L312, L350, L431) and never as plain SINGLE (0x03). A run of the pinned test with five added plain-SINGLE cases passes, so the node accepts them; only the test is missing.

### What is happening

Plain SIGHASH_SINGLE, which also commits to every input, has no valid case for any P2MR key type.

### Why it matters

A regression in the all-inputs part of the SINGLE sighash for P2MR would pass this functional test, and the P2MR vector files also lack plain SINGLE (see prior art).
