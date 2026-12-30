# Recorded evidence — Cap anti-fee-sniping height below the 500,000,000 locktime threshold

Question: Should wallet transaction creation avoid asserting when the tip height is 500,000,000 or higher by capping the automatic nLockTime at 499,999,999?

## FND-337910 — Custom signet height 500000000 can abort default wallet transaction creation

- Severity: **low** · Reviews: 3
- Full record: [FND-337910](https://shrincs.review/findings/FND-337910/)

The pinned node assigns the wallet tip height to nLockTime during default anti-fee-sniping and asserts that it is below 500,000,000. A current custom-signet tip at that height or higher can therefore abort transaction creation; one-second spacing reaches the boundary in about 15.84 years.

### What is happening

This concerns the node implementation, not the SHRINCS scheme itself. The height is not capped before the strict comparison. At height 500,000,000, equality fails unless the random rollback lowers it; from height 500,000,099, every rollback also fails. The assertion aborts the process rather than returning an ordinary wallet error.

### Why it matters

A one-second custom signet reaches the boundary in about 15.84 target-spacing years, or sooner if blocks arrive faster. Default wallet creation then becomes unreliable and soon always aborts while the tip remains current. Explicit locktimes, preset sequences, and lagging-tip behavior are unaffected controls. Consensus and key secrecy do not change.
