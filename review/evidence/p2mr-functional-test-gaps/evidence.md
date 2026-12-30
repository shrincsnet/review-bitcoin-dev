# Recorded evidence — Extend P2MR functional tests: leaf-length boundary, post-Tripwire funding, malformed key, ephemeral anchors

Question: Should feature_p2mr.py cover 252-256-byte leaf scripts, funding after the Tripwire trips, malformed -testp2mrtripwirekey values, and zero-fee ephemeral-dust spends?

## FND-336485 — make_tree omits 252-256-byte leaf scripts, leaving the TapLeaf length prefix boundary untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-336485](https://shrincs.review/findings/FND-336485/)

The 40 make_tree leaves have 24 script lengths from 1 to 6006 bytes, none 252-256; all 152 script vectors repeat those lengths. An off-by-one length threshold from 223 to 272 passes every P2MR functional case and vector while changing leaf hashes for 252-255-byte scripts.

### What is happening

This is a gap in the node's tests, not in the spending rules. The 40 leaf scripts in test/functional/feature_p2mr.py, lines 223-264, have 24 distinct lengths from 1 to 6006 bytes, but none is 252, 253, 254, 255 or 256 bytes; the nearest are 222 and 272. All 152 vectors in src/test/data/p2mr_script_vectors.json use only those same lengths, and the unit leaf-hash check at src/test/script_tests.cpp, lines 1722-1730, hashes only a 6-byte script. A wrong threshold anywhere from 223 to 272 produces the same length prefix for all 40 leaves and all 152 vectors.

### Why it matters

An implementation with such an off-by-one threshold passes every P2MR functional case and script vector while producing a different leaf hash, and therefore a different witness program, for scripts of 252 to 255 bytes. Those lengths are valid, so the tests would not catch the wrong commitment and independent implementations could disagree with the node.

## FND-336700 — feature_p2mr.py never funds a new P2MR output after the Tripwire trips

- Severity: **informational** · Reviews: 2
- Full record: [FND-336700](https://shrincs.review/findings/FND-336700/)

At shrincsnet/bitcoin-dev d8b78453, every fund call in test/functional/feature_p2mr.py precedes the tripping block at line 592; post-trip spends use only pre-funded coins. No case checks that paying to a P2MR address stays standard after the trip.

### What is happening

This finding is about the P2MR functional test in shrincsnet/bitcoin-dev, not about SHRINCS itself. All six funding calls in test/functional/feature_p2mr.py occur before the block at line 592 trips the Tripwire. The five calls that fund the tree's output (lines 490, 504, 553, 574 and 647) are all before it; after it the test only spends pre-funded coins, and no new P2MR tree is constructed.

### Why it matters

An implementation that refused new P2MR outputs while the Tripwire is tripped would pass every current test, because no P2MR output is funded after the trip. It would reject a standard payment to a P2MR address.

## FND-338111 — Malformed -testp2mrtripwirekey values are untested in the P2MR functional test

- Severity: **informational** · Reviews: 2
- Full record: [FND-338111](https://shrincs.review/findings/FND-338111/)

The only pinned test use of -testp2mrtripwirekey passes the valid 66-byte hex key from p521.generate_key(b"tripwire") at feature_p2mr.py line 152; no test exercises the non-hex or wrong-length startup rejection in chainparams.cpp lines 48-53.

### What is happening

This concerns the functional test, not the signature scheme. No pinned test passes a wrong-length or non-hexadecimal value to the option; the only use in the pinned test tree is the valid key at line 152. A node that silently ignored a malformed value, or accepted 65 or 67 bytes, would pass every existing test while changing the documented start-up rejection. Off-curve acceptance is already reported as a separate defect; this gap concerns only the checks the node does perform.

### Why it matters

Removing or weakening the hexadecimal or 66-byte check would not be caught, so the test could equally pass a node that starts with a wrong or default Tripwire key instead of exiting.

## FND-332110 — feature_p2mr.py never tests a zero-fee P2MR spend carrying an ephemeral dust or Pay-to-Anchor output

- Severity: **informational** · Reviews: 2
- Full record: [FND-332110](https://shrincs.review/findings/FND-332110/)

In test/functional/feature_p2mr.py, every P2MR spend pays a 20,000-sat fee to one 80,000-sat wallet output and uses version 2; no test checks a zero-fee P2MR spend carrying an ephemeral dust or Pay-to-Anchor output, nor package submission with a fee-paying child.

### What is happening

This finding is about the node's P2MR functional test suite, not the SHRINCS signature specification itself. In `test/functional/feature_p2mr.py` (lines 84-85 and 159-186), every P2MR spend is a version-2 transaction paying a 20,000-satoshi fee to a single 80,000-satoshi output; no test constructs a zero-fee P2MR spend carrying an ephemeral dust or Pay-to-Anchor output, nor submits one in a parent-child package.

### Why it matters

The node's unit tests check `SpendsNonAnchorWitnessProg` on witness-v2 inputs in isolation, and its existing ephemeral-dust and anchor functional tests never spend P2MR outputs. A regression in package mempool validation, witness-standardness handling, or zero-fee dust enforcement when combining large-witness P2MR spends with Pay-to-Anchor or dust outputs would pass the entire test suite undetected.
