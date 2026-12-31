# Recorded evidence — Add direct unit tests for the P2MR SignStep contract

Question: Should SignStep for P2MR have direct unit tests asserting empty ret, WITNESS_V2_P2MR type and unchanged missing fields?

## FND-355056 — No test asserts P2MR SignStep leaves empty ret, P2MR type and no missing fields

- Severity: **informational** · Reviews: 2
- Full record: [FND-355056](https://shrincs.review/findings/FND-355056/)

No unit or functional test directly asserts the P2MR SignStep contract: empty ret, WITNESS_V2_P2MR and unchanged missing_* fields. Census has 0 test SignStep refs, 0 missing-field refs and 0 P2MR functional signing calls; Solver and downstream results are tested separately.

### What is happening

This is about the node's tests, not the SHRINCS scheme. No unit test directly calls the static helper and checks all three pieces of leftover state. No P2MR functional test signs an input and asserts those values either. The tests cover the type and failure separately, not the complete contract.

### Why it matters

Future P2MR signing work can alter the returned vector, reported type, or missing-field bookkeeping while current tests stay green. PSBT code uses those fields to choose later roles, and wrapped outputs preserve different witness state. The current implementation is correct; only its regression coverage is incomplete.
