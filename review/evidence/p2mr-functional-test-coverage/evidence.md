# Recorded evidence — Extend feature_p2mr.py with Tripwire rebuild and non-32-byte decodescript checks

Question: Should feature_p2mr.py also check Tripwire height after a fresh sync or reindex, and decodescript output for non-32-byte witness v2 programs?

## FND-356992 — No test rebuilds Tripwire height from scratch sync or reindex

- Severity: **informational** · Reviews: 3
- Full record: [FND-356992](https://shrincs.review/findings/FND-356992/)

feature_p2mr.py checks Tripwire height after a same-datadir restart of node 0 and after a reorg, but never on a node that syncs the tripping block from scratch or restarts with reindex; no wrong height is shown, this is a coverage gap.

### What is happening

That restart reopens the same data directory, so it reads stored state rather than rebuilding it. The test starts three nodes at lines 146-155 and never adds a fresh enforcing node that syncs the tripping block from scratch, and it never restarts with reindex. The one node that only follows the chain does not enforce the Tripwire and its height is never checked.

### Why it matters

Modestly. If rebuilding state during first sync or reindex produced a different Tripwire height, or none, this test would still pass, and such a node could judge later ECC leaf spends differently from nodes that were live when the Tripwire tripped. No wrong height is shown; this is a coverage gap only.

## FND-375081 — feature_p2mr.py omits decodescript checks on non-32-byte v2 programs

- Severity: **informational** · Reviews: 2
- Full record: [FND-375081](https://shrincs.review/findings/FND-375081/)

At bitcoin-dev d8b78453, feature_p2mr.py calls decodescript only pre-activation on the 32B tree scriptPubKey (L491-492). It never checks decodescript on a non-32B witness v2 scriptPubKey after activation, leaving witness_unknown RPC output untested functionally.

### What is happening

Those two lines inside the pre-activation test are the only `decodescript` calls in the entire 680-line functional test. No test calls `decodescript` after P2MR activation, and no test passes a non-32-byte witness version 2 script to verify that the RPC classifies it as `witness_unknown`.

### Why it matters

The C++ unit tests verify that the script solver treats a 20-byte witness version 2 program as unknown, but the functional RPC surface is never checked for non-32-byte programs before or after activation. A regression in RPC formatting or descriptor mapping for non-32-byte version 2 outputs would pass the P2MR functional suite unnoticed.
