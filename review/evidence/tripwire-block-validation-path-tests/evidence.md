# Recorded evidence — Test Tripwire and ECC-disabled handling through ProcessNewBlock, assumevalid and multiple chainstates

Question: Is the Tripwire marker handled correctly when blocks arrive via submitblock, are connected with script checks skipped, or are seen by two chainstates?

## FND-175792 — No test rejects an ECC-leaf P2MR block through ConnectTip's overlay

- Severity: **informational** · Reviews: 3
- Full record: [FND-175792](https://shrincs.review/findings/FND-175792/)

Block-level ERR_ECC_DISABLED checks in feature_p2mr.py use generateblock (fails in TestBlockValidity before ConnectTip); p2mr_tests.cpp checks the flag only via VerifyScript. No pinned test sends an ECC-leaf block through ProcessNewBlock or P2P, leaving ConnectBlock's overlay marker read unpinned.

### What is happening

All block-level `ERR_ECC_DISABLED` checks in `feature_p2mr.py` use `generateblock`, including `check_invalid` L196-199 and the cases at L604-611. After the restart at L621-626 only `sendrawtransaction` is checked. `p2mr_tests.cpp` checks the flag only through `VerifyScript`. No functional, unit or fuzz test delivers an ECC-leaf block through `ProcessNewBlock`, `submitblock` or P2P and asserts rejection.

### Why it matters

Coverage gap only. A change to the overlay's base lookup or to marker visibility would not be caught on a rejected block; existing tests reject before ConnectBlock or at script level.

## FND-207424 — No test connects a block spending the Tripwire script with script verification skipped

- Severity: **informational** · Reviews: 3
- Full record: [FND-207424](https://shrincs.review/findings/FND-207424/)

The node's Tripwire detection in block connection (src/validation.cpp L2628-2635, L2643-2648) runs outside the script-verification guard (L2606-2626), so a block connected below the assumed-valid point still writes the marker. No pinned test reaches that path.

### What is happening

This is about the P2MR Tripwire in the node that implements SHRINCS, not about SHRINCS itself. No pinned test connects a block that spends the Tripwire script while script verification is skipped. The only functional test with a spendable Tripwire key mines the tripping block at the tip with verification on, and the unit test checks only the key, script and marker derivations. Moving the detection under the verification guard would change a sync from genesis, and no test would fail.

### Why it matters

Nothing is wrong today. A later change that ties the marker to script verification would change the marker a node records below its assumed-valid point, with nothing in the suite to catch it.

## FND-239085 — No node test exercises P2MR Tripwire state across two coexisting chainstates

- Severity: **informational** · Reviews: 3
- Full record: [FND-239085](https://shrincs.review/findings/FND-239085/)

No unit or functional test in shrincsnet/bitcoin-dev runs two coexisting chainstates with P2MR active, and no unit test exercises the Tripwire marker coin or IsP2MRTripwireTripped. The unit loop omits ChainType::TESTNET in line with testnet3 deprecation, with no runtime divergence.

### What is happening

This finding is about the P2MR Tripwire tests in the node that deploys SHRINCS, not about SHRINCS itself. No checked-in test ever runs two coexisting chainstates with P2MR active, and no unit test inserts, removes, or queries the marker coin. All functional Tripwire checks use one chainstate per process, and no AssumeUTXO test activates P2MR. Separately, the unit loop omits `ChainType::TESTNET`, matching testnet3 deprecation with no runtime divergence.

### Why it matters

The code currently isolates Tripwire state per chainstate, so nothing is broken today. Without a two-chainstate test, a regression reading the active chainstate's view instead of the caller's view, or caching tripped state on `ChainstateManager`, passes every checked-in test.
