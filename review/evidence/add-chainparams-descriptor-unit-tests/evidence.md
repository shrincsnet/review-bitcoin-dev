# Recorded evidence — Add unit tests for p2mr activation height parsing and addr() inference inside sh()

Question: Should unit tests cover -testactivationheight=p2mr@N parsing and the rule that InferDescriptor emits addr() only at the top level?

## FND-270849 — No unit test parses p2mr@N into P2MRHeight or checks rejection

- Severity: **informational** · Reviews: 3
- Full record: [FND-270849](https://shrincs.review/findings/FND-270849/)

No unit test builds chain parameters with -testactivationheight=p2mr@N or checks rejection of an unknown or out-of-range height. The only p2mr parse is functional at height 120; existing negative startup cases use other names and omit the upper bound.

### What is happening

This concerns the node implementation's test suite, not the scheme. No unit test builds chain parameters with -testactivationheight=p2mr@N and checks consensus.P2MRHeight. No unit test asserts rejection of a misspelled or differently-cased name or of a height at or above INT_MAX. The only p2mr parse is functional at height 120, and negative cases use other names.

### Why it matters

Without a unit test, a change that removes the height >= INT_MAX check or makes name lookup case-insensitive passes the existing suite: the functional p2mr case uses height 120 and lowercase p2mr, and negative cases use other names. The p2mr parsing contract and its bounds are not pinned by a unit assertion.

## FND-310966 — Unit tests do not catch non-top-level addr() inference inside sh()

- Severity: **informational** · Reviews: 3
- Full record: [FND-310966](https://shrincs.review/findings/FND-310966/)

Deleting the ctx != TOP guard at descriptor.cpp:2945 makes InferDescriptor emit sh(addr(...)) for P2SH-wrapped P2MR, strings Parse() rejects. All 10 pinned unit cases pass on it; a re-parse test catches it. Unmodified code emits top-level addr().

### What is happening

This finding concerns descriptor inference in the Bitcoin node software, not the SHRINCS signature scheme itself. For a P2SH output whose redeemScript is `OP_2` followed by a 32-byte program, `InferDescriptor` returns a top-level `addr()` descriptor for the outer P2SH hash, never `sh(addr(...))`. That behaviour relies on the early return at `src/script/descriptor.cpp`, line 2945. Deleting only that line makes `InferDescriptor` return `sh(addr(...))`, which `Parse()` rejects, while all ten unit test cases in `p2mr_tests` and `descriptor_tests` still pass.

### Why it matters

An edit to that early return can therefore make `InferDescriptor` emit strings its own parser refuses, and existing unit tests would not report it. The wallet migration code at `src/wallet/scriptpubkeyman.cpp`, lines 703 to 713 cites past bugs of this kind and drops any inferred script that does not re-parse. The unchanged code behaves correctly; this is only a test coverage gap.
