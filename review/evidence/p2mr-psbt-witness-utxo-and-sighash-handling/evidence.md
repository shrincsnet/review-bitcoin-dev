# Recorded evidence — Fix P2MR input handling in ProduceSignature, ProcessPSBT and signrawtransactionwithkey

Question: Should P2MR inputs be handled like Taproot inputs for witness_utxo population, sighash checks and missing-amount errors?

## FND-147390 — ProcessPSBT omits witness_utxo and retains full non_witness_utxo for P2MR inputs from txindex or mempool

- Severity: **low** · Reviews: 3
- Full record: [FND-147390](https://shrincs.review/findings/FND-147390/)

In shrincsnet/bitcoin-dev, ProcessPSBT (rawtransaction.cpp:173-236) sets witness_utxo for P2MR inputs from the UTXO set, but when the parent tx is in txindex or mempool it attaches non_witness_utxo and never sets witness_utxo because ProduceSignature (sign.cpp:800-808) omits WITNESS_V2_P2MR.

### What is happening

This finding is about the SHRINCSNET bitcoin-dev node, not the SHRINCS scheme itself. For an unsigned P2MR input whose witness_utxo is initially absent, ProcessPSBT attaches only non_witness_utxo whenever the parent is in the transaction index or mempool. Because ProduceSignature (src/script/sign.cpp, lines 800-808) omits P2MR, SignPSBTInput leaves witness_utxo null and RemoveUnnecessaryTransactions aborts dropping non_witness_utxo across the entire PSBT.

### Why it matters

Yes, at low severity for interoperability. Confirmed P2MR spends without a transaction index receive compact witness_utxo, while the same utxoupdatepsbt call on unconfirmed or indexed parents omits witness_utxo, bloats the PSBT with full parent transactions, blocks stripping on co-spent Taproot inputs, and breaks witness-only P2MR signers.

## FND-148441 — ProcessPSBT skips sighash checks on finalized P2MR inputs and strips non_witness_utxo

- Severity: **low** · Reviews: 2
- Full record: [FND-148441](https://shrincs.review/findings/FND-148441/)

In bitcoin-dev, ProcessPSBT (rawtransaction.cpp:214-238) skips SignPSBTInput when PSBTInputSigned is true, then calls RemoveUnnecessaryTransactions. For finalized SIGHASH_ANYONECANPAY P2MR inputs, this bypasses descriptorprocesspsbt sighash checks and strips non_witness_utxo.

### What is happening

This finding is about the SHRINCSNET `bitcoin-dev` node, not the SHRINCS scheme itself. Because `ProcessPSBT` skips `SignPSBTInput` whenever `PSBTInputSigned` is true, an already-finalized P2MR input bypasses two checks. First, `descriptorprocesspsbt` never checks an explicit `sighashtype` argument against finalized P2MR inputs. Second, finalized inputs omit `PSBT_IN_SIGHASH`, so `input.sighash_type` is empty when `RemoveUnnecessaryTransactions` runs. Because P2MR is witness version 2 rather than 0, `RemoveUnnecessaryTransactions` assumes `SIGHASH_DEFAULT` or `SIGHASH_ALL` and strips `non_witness_utxo` even when the P2MR input was signed with `SIGHASH_ANYONECANPAY`.

### Why it matters

For P2MR and Taproot inputs, `SIGHASH_ANYONECANPAY` commits only to the signing input's own output rather than all inputs' amounts. Stripping `non_witness_utxo` removes the full previous transaction that protects downstream `SIGHASH_ANYONECANPAY` co-signers and fee checks against `witness_utxo` amount spoofing, while `descriptorprocesspsbt` silently ignores explicit sighash mismatches on finalized inputs.

## FND-268767 — signrawtransactionwithkey omits Missing amount error for unsigned P2MR inputs

- Severity: **low** · Reviews: 2
- Full record: [FND-268767](https://shrincs.review/findings/FND-268767/)

When prevtxs omits amount for an unsigned P2MR input, the empty-witness path skips the Missing amount check and the RPC returns complete:false with a witness-version error instead of raising Missing amount.

### What is happening

This is about the node's signing RPC, not the SHRINCS scheme. P2MR is a version-2 witness program (doc/p2mr-pqc.md lines 32-39), and IsSegWitOutput in src/script/sign.cpp lines 1008-1012 treats any witness program as SegWit. SignStep returns false for WITNESS_V2_P2MR at lines 658-660, ProduceSignature leaves the witness empty, and line 1071 cannot fire when a prevtxs entry omits amount. The RPC therefore returns a normal complete:false result with the script error "Witness version reserved for soft-fork upgrades" instead of raising Missing amount.

### Why it matters

RPC callers that omit amount on an unsigned P2MR input do not get the documented missing-amount rejection; they get a normal JSON result with an unrelated witness-version error. Malformed prevtxs arguments are thus reported inconsistently with SegWit inputs that produce a witness. The transaction remains incomplete, so no signature, key or consensus property is broken.
