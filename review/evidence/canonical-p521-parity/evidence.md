# Recorded evidence — Read P-521 point parity from canonical SEC1 bytes at every site

Question: Should the Rust p521 crate and the node's P-521 code derive y-parity only from canonical SEC1 bytes, including inside lift_x, so wallet and node agree on small-y keys?

## FND-140873 — Canonical byte parity reads restore small-y P-521 sign/verify parity only with lift_x; a p521 upgrade does not

- Severity: **informational** · Reviews: 2
- Full record: [FND-140873](https://shrincs.review/findings/FND-140873/)

Answer to the follow-up on small-y P-521 parity: canonical SEC1 byte parity reads restore full wallet/node parity only if lift_x root selection is canonicalized too; the narrow 3-site patch leaves bdk verify rejecting node-valid signatures; upgrading p521 to 0.14.1 changes nothing.

### What is happening

Canonical byte parity reads restore parity only at all four decision points. Patching just the three `y_is_odd()` calls makes signatures from small-`y` keys verify in the node while the wallet's `verify` still rejects them: `lift_x` keeps the odd-`y` root, so verification computes `R + 2*e*P`, not `R`. Upgrading `p521` to 0.14.1 restores nothing: parity reads, decompression selection and carry chains are unchanged, reproducing raw `p + y` on all five points.

### Why it matters

An implementer fixing the three visible call sites would ship a wallet whose verify disagrees with the node exactly on the keys that motivated the fix; the upgrade is a false remedy. This settles the minimal complete patch.
