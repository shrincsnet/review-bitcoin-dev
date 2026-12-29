# Changes and sources — Fix P2MR handling in ProduceSignature, DummySignatureChecker and SignTransaction

ProduceSignature does not mark P2MR inputs as witness spends. As a result bitcoin-tx sign wipes pre-signed P2MR witnesses and skips its Missing amount check, and walletprocesspsbt omits witness_utxo and keeps non_witness_utxo. DummySignatureChecker also lacks a CheckP521Signature override, and SignTransaction's amount check misses negative amounts.

| File | Reason | Findings |
| --- | --- | --- |
| `src/psbt.cpp` | Add SCRIPT_VERIFY_P2MR to the flags used to verify finalized PSBT inputs so P2MR witnesses are validated the same way as other witness programs. | [FND-247306](https://shrincs.review/findings/FND-247306/) |