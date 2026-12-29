# Reproduction — Report missing redeemscript in analyzepsbt for witness_utxo-only P2SH-P2MR inputs

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/psbt.cpp`

## Cited source locations

- `src/script/sign.cpp:678-687` (`SignStep SCRIPTHASH sets sigdata.missing_redeem_script and returns false`) — FND-301629
- `src/rpc/rawtransaction.cpp:2046-2048` (`analyzepsbt missing.redeemscript emission`) — FND-301629

## Suggested fix for FND-301629

Fill out_sigdata before the require_witness_sig early return, or return the missing fields with the incomplete status, so analyzepsbt reports missing.redeemscript for witness_utxo-only inputs too.
