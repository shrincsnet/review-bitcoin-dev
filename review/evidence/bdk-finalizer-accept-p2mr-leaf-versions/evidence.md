# Recorded evidence — Accept all valid P2MR leaf versions in the miniscript PSBT finalizer

Question: Should the miniscript extract() path read the leaf version from the control block instead of requiring 0xc1?

## FND-162983 — bdk-hashcover miniscript extract() refuses P2MR inputs spent through 0xc2 or 0xc4 leaves that the node accepts

- Severity: **low** · Reviews: 4
- Full record: [FND-162983](https://shrincs.review/findings/FND-162983/)

bdk-hashcover's miniscript extract() accepts only P2MR control byte 0xc1. Inputs spent through 0xc2 or 0xc4 leaves fail with ControlBlockVerificationError, though the pinned node accepts them by consensus (depth 0 succeeds unexecuted; deeper 0xc2 and 0xc4 leaves run).

### What is happening

An input finalized through a `0xc2` or `0xc4` leaf, with a matching commitment, is refused with `ControlBlockVerificationError`. The node accepts the same input. It only requires the low bit of the control byte, and it hashes the leaf with the masked byte as its version. A test run on the pinned code confirms the refusal, and a `0xc0` control input extracts.

### Why it matters

A little. The check fails closed, no funds are at risk (inferred), and the pinned wallet does not call it. An earlier null-result record found that no wallet path reaches the refusal, and said that mixing both leaf kinds as standard spends did not arise. The shrincsnet HashCover branch, enforced on SHRINCSnet from height 1850, runs both.
