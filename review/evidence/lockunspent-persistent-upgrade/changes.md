# Changes and sources — Persist a lock upgraded from temporary to persistent in lockunspent

Locking a coin temporarily and then persistently writes the database record but leaves the in-memory flag temporary. Unlock then skips the database erase, and the coin is locked again after a wallet reload.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Documents the lockunspent temporary-then-persistent lock behaviour after reload, since the wallet code could not be safely edited from the visible source. | [FND-128162](https://shrincs.review/findings/FND-128162/) |