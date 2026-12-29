# Recorded evidence — Report missing redeemscript in analyzepsbt for witness_utxo-only P2SH-P2MR inputs

Question: Should analyzepsbt report missing.redeemscript when a P2SH-wrapped P2MR input has only a witness_utxo?

## FND-301629 — analyzepsbt omits missing.redeemscript for a witness_utxo-only P2SH-wrapped P2MR input

- Severity: **low** · Reviews: 3
- Full record: [FND-301629](https://shrincs.review/findings/FND-301629/)

At d8b78453 SignStep sets missing_redeem_script (sign.cpp L678-687), but SignPSBTInput returns INCOMPLETE at psbt.cpp L733 before filling out_sigdata at L749-754. analyzepsbt thus omits missing.redeemscript for a witness_utxo-only P2SH-wrapped P2MR input; non_witness_utxo reports it.

### What is happening

A P2SH-wrapped P2MR input whose PSBT has only witness_utxo and no redeem script takes that early return: SignStep sets sigdata.missing_redeem_script, but sigdata.witness stays false, so SignPSBTInput exits at L733 without filling out_sigdata. analyzepsbt then shows no missing.redeemscript. The same input with non_witness_utxo sets require_witness_sig false, skips the early return and reports the redeemscript hash.

### Why it matters

The RPC analysis omits the one field that tells an updater what to supply, so the input appears to have nothing missing while next is updater. No key or funds are exposed and P2MR signing is itself unimplemented at this pin.
