# Recorded evidence — Extend P2MR tests: multi-input Tripwire, post-Tripwire flags, CHECKSIGADD counters, empty hybrid3 slot

Question: Should the P2MR unit and functional tests cover multi-input Tripwire checks, post-Tripwire mempool flags, witness-supplied CHECKSIGADD counters, and the 2-of-3 case with an empty hybrid3 signature?

## FND-354071 — may_spend_ecc_leaf and P2MR fixtures only test 1-input txs, leaving MaySpendP2MREccLeaf vin loop untested

- Severity: **informational** · Reviews: 2
- Full record: [FND-354071](https://shrincs.review/findings/FND-354071/)

In bitcoin-dev src/test/p2mr_tests.cpp:289-309, may_spend_ecc_leaf hardcodes mtx.vin.resize(1) and all 160 P2MR vectors have vin.size()==1, leaving MaySpendP2MREccLeaf vin loop and continue branches untested against multi-input Tripwire eviction bypasses.

### What is happening

Because no test transaction ever has more than one input, the `for (const CTxIn& txin : tx.vin)` loop in `MaySpendP2MREccLeaf` and both of its `continue` statements (`if (stack.size() < 2) continue;` and `if (control.size() % TAPROOT_CONTROL_NODE_SIZE != P2MR_CONTROL_BASE_SIZE) continue;`) are never tested on a second input. As demonstrated by the mutation PoC, replacing either `continue` with `return false` (Mutant 1) or breaking after `vin[0]` (Mutant 2) still passes 7/7 assertions in `may_spend_ecc_leaf` and 100% of vector/functional tests, yet returns `false` whenever `vin[0]` is a legacy, non-P2MR segwit, or P2MR PQC (`0xc2`) input and `vin[1]` spends a P2MR ECC (`0xc4`) leaf.

### Why it matters

Yes, at low severity. `MaySpendP2MREccLeaf` is the mempool eviction predicate used when the P2MR quantum Tripwire triggers. Without multi-input test cases covering `vin[0]` non-ECC + `vin[1]` ECC (`0xc4`), a trivial loop or early-return regression silently breaks Tripwire mempool eviction for multi-input transactions while passing every test in the repository.

## FND-354073 — p2mr_tests.cpp never tests post-Tripwire mempool flags (STANDARD | P2MR | P2MR_ECC_DISABLED)

- Severity: **informational** · Reviews: 2
- Full record: [FND-354073](https://shrincs.review/findings/FND-354073/)

In bitcoin-dev src/test/p2mr_tests.cpp:78-94 and 141-147, neither script_vectors nor hybrid_secp256k1_vectors tests STANDARD_SCRIPT_VERIFY_FLAGS | SCRIPT_VERIFY_P2MR | SCRIPT_VERIFY_P2MR_ECC_DISABLED, leaving post-Tripwire mempool verification flags untested across all 160 P2MR vectors.

### What is happening

Neither `script_vectors` nor `hybrid_secp256k1_vectors` ever tests `STANDARD_SCRIPT_VERIFY_FLAGS | SCRIPT_VERIFY_P2MR | SCRIPT_VERIFY_P2MR_ECC_DISABLED` — the exact flag combination used for mempool acceptance once the P2MR Tripwire is tripped. Across `p2mr_script_vectors.json`, 12 rows have `standard_error != error` (4 `ecc=True` unknown-key rows: 127, 128, 132, 133; and 8 `ecc=False` non-standard rows: 70–72, 78–79, 90, 140–141). As shown by the PoC, a mutant that disables `SCRIPT_VERIFY_P2MR_ECC_DISABLED` when `STANDARD_SCRIPT_VERIFY_FLAGS` is also set passes 936/936 (100%) of `p2mr_tests.cpp` assertions while wrongly accepting 15 valid ECC spends into the post-Tripwire mempool and diverging on all 49 `ecc=True` vectors.

### Why it matters

Yes, at low severity. Post-Tripwire mempool policy is a primary defense layer preventing ECC-leaf spends from propagating after Tripwire activation. Leaving its exact verification flag set out of both vector test runners creates a blind spot for flag-interaction and error-precedence regressions between standardness checks and `SCRIPT_VERIFY_P2MR_ECC_DISABLED`.

## FND-333526 — make_tree omits witness-supplied negative, non-minimal and five-byte OP_CHECKSIGADD counters

- Severity: **informational** · Reviews: 3
- Full record: [FND-333526](https://shrincs.review/findings/FND-333526/)

In test/functional/feature_p2mr.py lines 227, 230 and 252, all three OP_CHECKSIGADD leaves take their number from OP_CHECKSIG; the 152 script vectors and 8 hybrid vectors add none. Negative, non-minimal and five-byte witness-supplied numbers are untested in both 0xc2 and 0xc4.

### What is happening

This concerns one implementation's test suite, not the scheme itself. No leaf gives OP_CHECKSIGADD a witness-supplied number. Thus a minimal negative number such as 0x81 for -1, a non-minimal encoding that SCRIPT_VERIFY_MINIMALDATA must reject when src/script/interpreter.cpp line 1207 builds the number, and a five-byte encoding that must fail as a script number before EvalChecksig at line 1211 are untested in both 0xc2 and 0xc4.

### Why it matters

An independent P2MR verifier, or a leaf-version-specific implementation, that rejects negative numbers, always or never enforces minimal encoding, or checks the signature before or instead of rejecting a five-byte number passes every existing P2MR test while changing acceptance, rejection, error precedence or the computed sum. Implementers receive no P2MR test that covers these BIP 342 rules; the only related tests run leaf version 0xc0.

## FND-347919 — No valid pqc_hybrid3_2of3 case leaves the hybrid3 signature empty

- Severity: **informational** · Reviews: 3
- Full record: [FND-347919](https://shrincs.review/findings/FND-347919/)

The two passing 2-of-3 cases empty the SHRINCS or hybrid slot. The only case with an empty hybrid3 slot gives a hybrid3 signature to the hybrid key and fails P-521 verification, so no passing case checks SHRINCS plus empty hybrid3 plus hybrid.

### What is happening

This is about the node's functional test, not the SHRINCS scheme itself. Only two spends pass: one leaves the SHRINCS signature empty and one leaves the hybrid signature empty. Line 386 leaves the hybrid3 signature empty but gives that hybrid3 signature to the hybrid key, deliberately causing a P-521 error.

### Why it matters

An empty signature adds zero without checking the signature's components. A regression specific to skipping the three-part hybrid verification while the other two checks add one each could pass all existing cases without producing a successful spend for this combination.
