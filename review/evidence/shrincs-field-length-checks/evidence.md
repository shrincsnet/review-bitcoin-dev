# Recorded evidence — Enforce 16-byte pk_seed and sl_root in SLH-DSA sign and verify

Question: Should slh_dsa_sign and slh_dsa_verify reject pk_seed or sl_root that is not exactly 16 bytes before any hashing?

## FND-276294 — slh_dsa_verify accepts non-16-byte pk_seed and sl_root and reaches hypertree_verify

- Severity: **low** · Reviews: 3
- Full record: [FND-276294](https://shrincs.review/findings/FND-276294/)

No pk_root or key parser exists: the 48-byte key is pk_seed || sl_root || sf_root; shrincs_verify rejects non-48-byte keys before slicing 16/16/16. slh_dsa_verify/slh_dsa_sign omit runtime 16-byte checks on pk_seed/sl_root; 15-, 17-, 32-byte values pass and slh_dsa_verify calls hypertree_verify.

### What is happening

This concerns the standalone SLH-DSA entry points in the reference implementation and pseudocode, not the scheme. Both annotate pk_seed and sl_root as 16 bytes but do not check their lengths. Direct verify calls with a valid 5,776-byte signature and 15-, 17-, or 32-byte fields proceed through message hashing and FORS recovery to the hypertree call; direct signing also accepts them. Only the outer verifier enforces the 48-byte total and fixed slices.

### Why it matters

Callers through the top-level verifier or node implementation are protected by the 48-byte gate. Direct callers of the standalone component, defined as the standard algorithms, get no rejection of wrong field lengths; variable-length fields shift hash prefix boundaries and reach the hypertree stage. No signature forgery or acceptance follows at the top-level boundary.
