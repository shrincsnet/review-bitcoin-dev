# Changes and sources — Enforce 16-byte pk_seed and sl_root in SLH-DSA sign and verify

shrincs_verify slices the 48-byte key into three 16-byte fields, but the inner functions have no runtime length checks. Values of 15, 17 or 32 bytes reach hypertree_verify.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/shrincs.cpp` | Reject pk_seed or sl_root that is not exactly 16 bytes at the entry of slh_dsa_verify, before any hashing, FORS or hypertree call. | [FND-276294](https://shrincs.review/findings/FND-276294/) |