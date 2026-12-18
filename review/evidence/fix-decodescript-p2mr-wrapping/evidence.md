# Recorded evidence — Stop decodescript from emitting unspendable wrapper addresses for P2MR leaf scripts

Question: Should decodescript refuse to emit p2sh, P2WSH and p2sh-segwit addresses for P2MR single-key leaf scripts that use non-ECDSA key pushes?

## FND-096108 — decodescript emits unspendable p2sh and segwit P2WSH addresses for P2MR leaf scripts

- Severity: **low** · Reviews: 3
- Full record: [FND-096108](https://shrincs.review/findings/FND-096108/)

In shrincsnet/bitcoin-dev, decodescript refuses to wrap WITNESS_V2_P2MR scriptPubKeys and Tapscript opcodes, but classifies all five canonical P2MR 0xc2 and 0xc4 single-key leaf scripts as NONSTANDARD and emits provably permanently unspendable p2sh, P2WSH, and p2sh-segwit addresses.

### What is happening

This finding is about the SHRINCSNET node implementation (`shrincsnet/bitcoin-dev`), not the SHRINCS specification. All five canonical single-key P2MR `0xc2` and `0xc4` leaf scripts push a 49-, 66-, 98-, 115-, or 147-byte public key followed by `OP_CHECKSIG`. Because `Solver` classifies them as `NONSTANDARD` and they use no Tapscript-only opcodes, both `can_wrap` and `can_wrap_P2WSH` return true, emitting wrapped P2SH and P2WSH addresses that can never pass legacy or SegWit v0 ECDSA key-size checks.

### Why it matters

Yes. Any user or tool passing a P2MR leaf script to `decodescript` receives `p2sh`, `segwit.address`, and `segwit.p2sh-segwit` addresses whose funds are provably permanently unspendable.
