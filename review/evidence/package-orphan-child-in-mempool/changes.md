# Changes and sources — Avoid Assume(false) when a 1p1c package child is already in the mempool

An orphan child admitted through a non-P2P path stays in the orphanage. When a peer re-sends the parent's reconsiderable witness variant, 1p1c evaluation returns MEMPOOL_ENTRY and hits Assume(false). This PR skips or erases such children.

| File | Reason | Findings |
| --- | --- | --- |
| `src/validation.h` | Documents that MEMPOOL_ENTRY can legitimately be returned for caller-assembled package members, so callers must not assume it is unreachable. | [FND-134901](https://shrincs.review/findings/FND-134901/) |