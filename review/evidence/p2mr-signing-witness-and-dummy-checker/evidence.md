# Recorded evidence — Fix P2MR handling in ProduceSignature, DummySignatureChecker and SignTransaction

Question: Should the signing code treat P2MR inputs like Taproot inputs so existing witnesses survive, witness_utxo is filled, and a missing amount is detected?

## FND-247306 — walletprocesspsbt omits witness_utxo on wallet-paid P2MR inputs and retains co-spent Taproot parents

- Severity: **low** · Reviews: 4
- Full record: [FND-247306](https://shrincs.review/findings/FND-247306/)

In shrincsnet/bitcoin-dev, walletprocesspsbt attaches non_witness_utxo from mapWallet via CWallet::FillPSBT, but ProduceSignature omits WITNESS_V2_P2MR so witness_utxo stays null and RemoveUnnecessaryTransactions retains non_witness_utxo on P2MR and co-spent Taproot inputs.

### What is happening

This finding is about the SHRINCSNET `bitcoin-dev` node wallet, not the SHRINCS scheme itself. When a wallet pays a P2MR output and a Taproot output and `walletprocesspsbt` processes a PSBT spending both without UTXO fields, `SignStep` (`src/script/sign.cpp`, lines 658–660) returns false for `WITNESS_V2_P2MR` and `ProduceSignature` omits it from lines 800–808. `witness_utxo` stays absent on P2MR, and `RemoveUnnecessaryTransactions` keeps full `non_witness_utxo` parents on both P2MR and co-spent Taproot inputs, whereas Taproot alone gets `witness_utxo` and drops `non_witness_utxo`.

### Why it matters

Yes, at low severity for PSBT size and interoperability. Unlike `utxoupdatepsbt`, which sets compact `witness_utxo` on confirmed spends without a transaction index, `walletprocesspsbt` attaches `mapWallet` parents for unsigned wallet-known inputs with no UTXO-set fallback, bloating mixed PSBTs and forcing P2MR signers to parse `non_witness_utxo`.

## FND-286813 — bitcoin-tx sign silently clears pre-existing P2MR witnesses and bypasses its Missing amount check

- Severity: **low** · Reviews: 3
- Full record: [FND-286813](https://shrincs.review/findings/FND-286813/)

In shrincsnet/bitcoin-dev, bitcoin-tx sign runs DataFromTransaction without SCRIPT_VERIFY_P2MR and ProduceSignature without WITNESS_V2_P2MR witness preservation, silently wiping every pre-signed P2MR witness in prevtxs, bypassing its Missing amount check, and exiting 0.

### What is happening

This finding is about the bitcoin-tx utility in shrincsnet/bitcoin-dev, not the SHRINCS scheme itself. When bitcoin-tx sign processes a transaction with a pre-signed native P2MR input in prevtxs, DataFromTransaction (src/script/sign.cpp, lines 855-869) fails verification because STANDARD_SCRIPT_VERIFY_FLAGS omits SCRIPT_VERIFY_P2MR. SignStep (lines 658-660) returns false, ProduceSignature omits WITNESS_V2_P2MR at lines 800-808 and clears the witness at line 810, the Missing amount check at src/bitcoin-tx.cpp lines 687-689 sees an empty witness and never fires, and bitcoin-tx prints the witness-stripped transaction with exit status zero.

### Why it matters

Yes, at low severity. Although bitcoin-tx cannot sign Taproot inputs either, it preserves pre-signed Taproot witnesses and enforces Missing amount on them. When an external signer signs a P2MR input first and bitcoin-tx signs another input, bitcoin-tx silently erases every P2MR witness—even on signature-free leaves—and outputs an invalid transaction without warning.

## FND-297270 — SignTransaction skips Missing amount for negative amount on P2WSH-wrapped P2MR

- Severity: **low** · Reviews: 3
- Full record: [FND-297270](https://shrincs.review/findings/FND-297270/)

At line 1071 SignTransaction tests amount == MAX_MONEY rather than MoneyRange(amount), so a negative coin amount from an internal caller bypasses Missing amount for a P2WSH-wrapped P2MR input and falls through to VerifyScript.

### What is happening

This is about the node's signing helper, not the SHRINCS scheme. Line 1071 tests only equality with MAX_MONEY instead of the range check at lines 66-67. When an internal caller supplies a negative coin amount such as -1 for a P2WSH-wrapped P2MR input whose witness stack is non-empty after line 797, line 1071 is false, line 1072 is skipped, and line 1077 runs VerifyScript, which records the cleanstack error rather than Missing amount.

### Why it matters

C++ callers that supply the coins map directly and pass a negative amount do not receive the Missing amount error the same helper records for MAX_MONEY. Public signing RPCs reject negative amounts before this point. No signature is produced for the P2MR input, the transaction stays incomplete, and no consensus rule changes.

## FND-151737 — DummySignatureChecker omits CheckP521Signature, rejecting non-empty Taproot P-521 checks with unset serror

- Severity: **low** · Reviews: 3
- Full record: [FND-151737](https://shrincs.review/findings/FND-151737/)

At bitcoin-dev hashcover 7c25529b, PR #122 adds BaseSignatureChecker::CheckP521Signature and overrides it in transaction and deferring checkers, but omits DummySignatureChecker in src/script/sign.cpp, rejecting non-empty P-521 checks and leaving serror unset.

### What is happening

This is about the SHRINCSnet Bitcoin Core node's dummy signature checker on its `hashcover` branch, not the SHRINCS signature scheme itself. `DummySignatureChecker` does not override `CheckP521Signature`. Any call to `VerifyScript` or `EvalScript` using `DUMMY_CHECKER` with `SCRIPT_VERIFY_P521` enabled on a Taproot or P2MR `0xc0` script with a 66-byte P-521 key and non-empty signature falls through to `BaseSignatureChecker::CheckP521Signature`, rejecting the script and leaving `serror` unset (`SCRIPT_ERR_UNKNOWN_ERROR`).

### Why it matters

Consensus and mempool validation use transaction signature checkers and are unaffected. However, wallet fee/size estimation helpers and script tests that rely on `DUMMY_CHECKER` to simulate valid signatures cannot evaluate P-521 tapscript spends and receive an unset `SCRIPT_ERR_UNKNOWN_ERROR` error code.
