# Changes and sources — Report failure when wallet dump import cannot commit its transaction

CreateFromDump ignores the return value of TxnCommit(). If the commit fails, the batch destructor aborts the transaction, every imported record is discarded, and the function still returns true. The fix checks the result, sets an error and returns false so existing cleanup removes the empty wallet files.

| File | Reason | Findings |
| --- | --- | --- |
| `src/wallet/dump.cpp` | Check the result of TxnCommit() and, on failure, set an error and return false so the empty wallet files are cleaned up instead of reporting success. | [FND-021736](https://shrincs.review/findings/FND-021736/) |