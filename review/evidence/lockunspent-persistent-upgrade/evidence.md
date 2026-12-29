# Recorded evidence — Persist a lock upgraded from temporary to persistent in lockunspent

Question: Should repeating a lock with persistent=true update the stored flag, so that unlocking erases the database record?

## FND-128162 — lockunspent: a temporary lock made persistent and then unlocked comes back after the wallet is reloaded

- Severity: **low** · Reviews: 3
- Full record: [FND-128162](https://shrincs.review/findings/FND-128162/)

Locking a coin temporarily and then again with persistent=true writes the lock to the wallet database but leaves the in-memory flag at temporary. Unlocking then skips the database erase. After a reload or restart the coin is locked again, and funding that needs it fails with Insufficient funds.

### What is happening

This is about the wallet of the SHRINCSNET node, not about SHRINCS itself. If a coin is locked without `persistent` and then locked again with `persistent=true`, the wallet writes the lock to its database but still remembers it as a temporary one. Unlocking the coin then clears memory only. The record stays in the database, and the next time the wallet is loaded the coin is locked again, although the user unlocked it.

### Why it matters

A little. After a restart the wallet silently leaves the coin out of automatic coin selection, so a payment can fail with "Insufficient funds" or use other coins than expected. Nothing is lost: unlocking again fixes it. No rule of the network is affected.
