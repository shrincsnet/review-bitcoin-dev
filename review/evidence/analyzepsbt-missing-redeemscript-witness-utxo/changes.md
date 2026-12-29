# Changes and sources — Report missing redeemscript in analyzepsbt for witness_utxo-only P2SH-P2MR inputs

SignPSBTInput returns INCOMPLETE before it copies out_sigdata, so the missing redeem script is lost for witness_utxo-only inputs, while non_witness_utxo inputs report it. Populate out_sigdata before the early return so both input forms report the same information.

| File | Reason | Findings |
| --- | --- | --- |
| `src/psbt.cpp` | Copy missing pubkeys, sigs, redeem script and witness script into the caller's SignatureData on all return paths, so the early INCOMPLETE return for witness_utxo-only inputs no longer hides missing.redeemscript from analyzepsbt. | [FND-301629](https://shrincs.review/findings/FND-301629/) |