# Recorded evidence — Expose the P-521 verification flag in libbitcoinkernel

Question: Should libbitcoinkernel expose SCRIPT_VERIFY_P521 (bit 24) so callers can verify Taproot spends with P-521 signatures correctly?

## FND-246087 — libbitcoinkernel omits SCRIPT_VERIFY_P521, accepting Taproot spends with invalid P-521 signatures

- Severity: **low** · Reviews: 3
- Full record: [FND-246087](https://shrincs.review/findings/FND-246087/)

At bitcoin-dev 7c25529b55, SHRINCSnet activates SCRIPT_VERIFY_P521 at height 6990, yet libbitcoinkernel omits bit 24 from btck_ScriptVerificationFlags_ALL and asserts on unknown bits, so btck_script_pubkey_verify accepts invalid P-521 Taproot spends under every accepted flag.

### What is happening

This finding concerns the SHRINCSNET node's `libbitcoinkernel` C library, not the SHRINCS signature scheme itself. `btck_ScriptVerificationFlags` (`src/kernel/bitcoinkernel.h`, lines 526-541) omits `SCRIPT_VERIFY_P521` and `SCRIPT_VERIFY_DISCOURAGE_UPGRADABLE_PUBKEYTYPE`, ending at `TAPROOT` (bit 17). In `btck_script_pubkey_verify` (`src/kernel/bitcoinkernel.cpp`, line 671), `assert((flags & ~btck_ScriptVerificationFlags_ALL) == 0)` aborts with `SIGABRT` if a caller passes bit 24. Under every flag combination the library accepts, `EvalChecksigTapscript` treats a 66-byte key as an unknown public key type and reports valid for any non-empty signature.

### Why it matters

An embedder calling `btck_script_pubkey_verify` on ordinary witness v1 Taproot spends accepts invalid P-521 signatures that SHRINCSnet blocks reject from height 6990, including inside `libbitcoinkernel` itself via `btck_chain_parameters_create_signet`. Because `BUILD_KERNEL_LIB` is experimental and off by default and full-node consensus is unaffected, impact is low.
