# Recorded evidence — Add a stateless SHRINCS test that signs with 16-byte opt_rand

Question: Should the test framework let ShrincsKey.sign accept opt_rand and test that hedged signatures differ from deterministic ones?

## FND-339772 — Node tests never pass a 16-byte opt_rand or check hedged signatures differ

- Severity: **informational** · Reviews: 3
- Full record: [FND-339772](https://shrincs.review/findings/FND-339772/)

Every stateless case in feature_p2mr.py reaches ShrincsKey.sign, which hardcodes opt_rand=None, and no existing test supplies 16-byte opt_rand or compares hedged signatures. A signer that ignores opt_rand passes all existing tests while changing R and the signature.

### What is happening

This concerns the node implementation's test helpers, not the SHRINCS scheme. A signer that dropped opt_rand and always used pk_seed would pass every existing test: verification accepts both variants, the stored stateless vectors contain no opt_rand field, and the only call at p2mr.py, line 93 passes None.

### Why it matters

A conforming hedged implementation must use the supplied 16-byte value in PRF_msg_sl, changing the computed R and the signature. Without a test that supplies such a value and compares outputs, a regression ignoring opt_rand or substituting pk_seed is undetected, leaving the requirement at the BIP text, lines 1092-1094, untested.
