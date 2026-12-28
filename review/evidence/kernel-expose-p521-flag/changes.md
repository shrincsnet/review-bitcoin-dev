# Changes and sources — Expose the P-521 verification flag in libbitcoinkernel

The node activates SCRIPT_VERIFY_P521, but libbitcoinkernel leaves bit 24 out of its accepted flag set. As a result, btck_script_pubkey_verify accepts Taproot spends with invalid P-521 signatures under every accepted flag combination. The PR adds the flag to the C API and the C++ wrapper and tests it.

| File | Reason | Findings |
| --- | --- | --- |
| `src/kernel/bitcoinkernel.h` | Define the P521 flag (bit 24) and include it in the ALL mask so callers can request P-521 verification without tripping the unknown-flag check. | [FND-246087](https://shrincs.review/findings/FND-246087/) |
| `src/kernel/bitcoinkernel_wrapper.h` | Add the matching P521 entry to the C++ ScriptVerificationFlags enum so the wrapper exposes the new flag. | [FND-246087](https://shrincs.review/findings/FND-246087/) |