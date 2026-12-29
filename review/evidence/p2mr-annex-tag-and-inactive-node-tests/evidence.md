# Recorded evidence — Test trailing 0x51 control block and mempool rejection on non-activating node

Question: Should feature_p2mr.py pin that a trailing 0x51 item is a control block rather than an annex, and that a non-activating node rejects witness v2 spends from its mempool?

## FND-330020 — P2MR tests miss trailing 0x51 item; masked annex tag rejects valid leaf-version-0x50 spend

- Severity: **informational** · Reviews: 3
- Full record: [FND-330020](https://shrincs.review/findings/FND-330020/)

feature_p2mr.py tests non-0x50 control bytes 0xc1/0xc3/0xc5/0xc7 and a two-element one-byte 0x50 rejection at L555, but no pinned witness or vector ends in 0x51. Masking bit 0 in the annex tag check passes every pinned test yet rejects the valid single-leaf [script, 0x51] spend.

### What is happening

The functional test's only annex starts 0x50 (line 313); other spends end in control bytes 0xc1, 0xc3, 0xc5, 0xc7, or empty. None ends in 0x51, the control byte for leaf version 0x50. A check masking the annex tag's low bit, accepting 0x50 and 0x51 alike, passes every pinned test and all 152 vectors, yet rejects a valid single-leaf witness with control byte 0x51; line 555 tests only the one-byte 0x50 rejection.

### Why it matters

The specification requires that only a last element starting 0x50 is an annex: "If there are three or more and the last one starts with 0x50, it is the annex" (lines 50-51), and a 0x51 first byte is a control block for leaf version 0x50, valid without running the script (lines 52-54, 62-66). A wrong version masking the annex tag's low bit passes every existing test but rejects a valid single-leaf leaf-version-0x50 spend.

## FND-330078 — feature_p2mr.py never tests mempool rejection of P2MR spends on non-activating node 2

- Severity: **informational** · Reviews: 2
- Full record: [FND-330078](https://shrincs.review/findings/FND-330078/)

In test/functional/feature_p2mr.py, node 2 never activates P2MR and runs with -acceptnonstdtxn=0, but the test only checks its deployment info and block sync, never calling sendrawtransaction or testmempoolaccept on node 2 to verify it rejects witness-v2 spends from its mempool.

### What is happening

This finding is about the functional test script test/functional/feature_p2mr.py, not the SHRINCS scheme itself. The test checks that node 0 rejects a pre-activation garbage spend from its mempool and accepts it in a block, and it checks that node 2 does not list P2MR as a deployment. However, it never submits either a pre-activation or a post-activation P2MR spend to node 2's mempool.

### Why it matters

Non-upgraded nodes with acceptnonstdtxn disabled are expected to reject witness version 2 spends from their mempool while still accepting them in synced blocks. Without a mempool check on node 2, a regression that breaks witness version 2 standardness rejection on non-activating nodes would not be caught by this test.
