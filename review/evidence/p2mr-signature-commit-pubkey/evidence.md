# Recorded evidence — Commit to the full public key in the P2MR signature message

Question: Should the P2MR signature hash commit to the entire hybrid public key (including key type byte) rather than only the 1-byte key_version?

## FND-358100 — P2MR signature message omits the public key, allowing hybrid signature parts to be reused across keys

- Severity: **medium** · Reviews: 2
- Full record: [FND-358100](https://shrincs.review/findings/FND-358100/)

In bitcoin-dev CheckP2MRSignature, SignatureHashSchnorr commits to the 1-byte key_version instead of the full hybrid public key. When two same-type hybrid keys in one leaf share their leading component key(s), the leading signature part(s) transfer across keys without breaking the shared scheme.

### What is happening

This finding concerns the P2MR hybrid signature check in `bitcoin-dev`, not the standalone SHRINCS algorithm. Because the signature message commits only to `key_version` and omits the public key, two distinct same-type hybrid keys in one leaf that share leading component key(s) compute the same signature message `m` under the same hash type and code-separator position. Leading signature part(s) created for one key therefore verify unchanged under the other.

### Why it matters

Yes. In a 2-of-2 threshold leaf or condition-gated branch where two same-type hybrid keys share an elliptic-curve key, an attacker who observes one key's signature and breaks or controls only the other key's unshared trailing scheme(s) can forge a hybrid signature for the second key without breaking the shared unbroken scheme(s). `doc/p2mr-pqc.md` neither prevents nor warns against this.
