# Changes and sources — Reject non-ranged addr() descriptors during external signer setup

Signer setup imports a top-level addr() descriptor without the IsRange check that importdescriptors enforces. A P2MR addr() descriptor reports BECH32M and replaces the active BECH32M manager with a non-ranged one that cannot issue addresses. The PR adds the range check before activation.

| File | Reason | Findings |
| --- | --- | --- |
| `src/wallet/wallet.cpp` | Skip non-ranged signer descriptors before they are activated, so a P2MR addr() entry cannot overwrite the ranged BECH32M external manager. | [FND-304813](https://shrincs.review/findings/FND-304813/) |