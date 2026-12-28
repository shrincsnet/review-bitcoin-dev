# Changes and sources — Fix P2MR input handling in ProduceSignature, ProcessPSBT and signrawtransactionwithkey

ProduceSignature omits WITNESS_V2_P2MR, so ProcessPSBT keeps the full non_witness_utxo and never sets witness_utxo for P2MR inputs from txindex or mempool. Finalized ANYONECANPAY P2MR inputs bypass sighash checks and lose non_witness_utxo. signrawtransactionwithkey also skips the Missing amount error for unsigned P2MR inputs. Align P2MR with the Taproot code paths in all three places.

| File | Reason | Findings |
| --- | --- | --- |
| `src/rpc/rawtransaction.cpp` | Populate witness_utxo for P2MR inputs whose parent transaction was found in the txindex or mempool, instead of leaving only non_witness_utxo. | [FND-147390](https://shrincs.review/findings/FND-147390/) |