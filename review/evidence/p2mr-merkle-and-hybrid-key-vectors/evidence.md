# Recorded evidence — Add Merkle high-bit mutation and two-distinct-P-521-key hybrid test cases

Question: Should the P2MR tests mutate a high bit of a later Merkle branch node and spend a 0xc2 leaf holding two distinct P-521 keys?

## FND-329909 — Merkle branch tests miss high-bit mutations beyond the first node

- Severity: **informational** · Reviews: 3
- Full record: [FND-329909](https://shrincs.review/findings/FND-329909/)

The sole Merkle-node mutation flips bit 0 of the first node. Clearing 0x10 in byte 5 of only branch index 4 preserves all 46 accepted roots and all 150 existing root-match outcomes; a new index-4 high-bit case distinguishes that selective mask.

### What is happening

This finding concerns the SHRINCSNET node's tests, not the SHRINCS signature scheme itself. Control byte 5 is byte 4 of branch index 0, so the only Merkle-node value mutation changes its lowest bit. No negative case changes a high bit of a later branch node.

### Why it matters

A selective mask clearing `0x10` in byte 5 only at branch index 4 leaves every checked-in root-match outcome unchanged, including all accepted spends. The specified root equality could therefore regress at that position without the suite noticing, although the current implementation hashes the complete sibling.

## FND-331073 — No 0xc2 script test commits two distinct P-521 keys to hybrid checks

- Severity: **informational** · Reviews: 2
- Full record: [FND-331073](https://shrincs.review/findings/FND-331073/)

All 24 PQC leaves in feature_p2mr.py use only p521_pubkey1 for every hybrid key, including both keys of pqc_hybrid3_2of3; every 0xc2 script in the functional cases and 152 script vectors holds at most one P-521 key. A verifier reusing one P-521 key across hybrid checks would pass every test.

### What is happening

This is a test-coverage issue in one implementation's test suite, not in the consensus code. In test/functional/feature_p2mr.py, lines 201-266, every hybrid key in a 0xc2 leaf uses p521_pubkey1, and the two hybrid keys of pqc_hybrid3_2of3 (lines 230 and 384-386) use that same key twice. No case, and no row of the 152 script vectors, places two distinct P-521 keys in one 0xc2 script; distinct P-521 keys in one script occur only under the other leaf version.

### Why it matters

A 0xc2 implementation that reused the first hybrid key's P-521 component for later hybrid checks in the same script would pass every existing test, yet reject a valid two-key script or accept a signature under the wrong key. Implementers porting the verifier therefore get no test that distinguishes independent per-key P-521 verification.
