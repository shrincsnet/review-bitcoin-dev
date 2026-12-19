# Recorded evidence — Report failure when wallet dump import cannot commit its transaction

Question: Should wallet::CreateFromDump return failure when batch->TxnCommit() fails instead of reporting success on an empty wallet?

## FND-021736 — bitcoin-dev CreateFromDump ignores batch->TxnCommit() failure, silently rolling back wallet import

- Severity: **low** · Reviews: 3
- Full record: [FND-021736](https://shrincs.review/findings/FND-021736/)

In shrincsnet/bitcoin-dev, wallet::CreateFromDump ignores the boolean return value of batch->TxnCommit(); if COMMIT TRANSACTION fails, batch.reset() invokes TxnAbort() and discards every imported record while CreateFromDump returns true with an empty wallet DB.

### What is happening

The routine calls the database transaction commit function without checking its boolean return value. When the database commit fails, the transaction stays open while the function's success flag remains true. Immediately afterward, resetting the database batch object closes the batch, detects the uncommitted transaction, and rolls back every imported record. Because the success flag was never cleared, cleanup is skipped and the function reports success.

### Why it matters

Yes. If committing the imported wallet fails due to a full disk or file-system error during finalization, every private key, descriptor, and transaction from the dump is silently discarded. The tool returns success and leaves behind a valid but completely empty wallet database on disk, risking severe user confusion or lost backups if the operator deletes the dump file afterward.
