# Recorded evidence — Add sigop validation weight budget boundary tests for P2MR 0xc2 leaves

Question: Should feature_p2mr.py cover the sigop validation weight budget boundary (floor((witness size + 50) / 50)) for 0xc2 P2MR leaves, including unknown-prefix keys?

## FND-375080 — feature_p2mr.py omits 0xc2 sigop validation weight budget boundary tests

- Severity: **informational** · Reviews: 3
- Full record: [FND-375080](https://shrincs.review/findings/FND-375080/)

In bitcoin-dev d8b78453, feature_p2mr.py never tests SCRIPT_ERR_TAPSCRIPT_VALIDATION_WEIGHT or the floor((witness size + 50)/50) sigop budget boundary on 0xc2 P2MR leaves (including unknown-prefix keys). EvalChecksigP2MR debits before dispatch, but neither functional nor p2mr_tests covers the limit.

### What is happening

The P2MR functional test suite never builds a `0xc2` leaf sitting at the exact budget limit or one signature check past it. Unknown-prefix keys appear only in single-checksig leaves, and the unit test file contains no validation-weight or sigop-budget checks either.

### Why it matters

The current node code debits the budget before dispatching on key type, so consensus behavior is currently correct. Without a test pinning the exact boundary and limit-plus-one failure using unknown-prefix keys, a future refactor moving key-type dispatch above the debit could break key-type independence silently.
