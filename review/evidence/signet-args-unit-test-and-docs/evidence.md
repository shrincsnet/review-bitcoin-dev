# Recorded evidence — Test signet seed/blocktime storage and document -signetchallenge requirement

Question: Should ReadSigNetArgs have unit coverage for -signetseednode and -signetblocktime, and should the help text state that -signetblocktime requires -signetchallenge?

## FND-360981 — No unit test verifies -signetseednode or -signetblocktime storage in ReadSigNetArgs

- Severity: **informational** · Reviews: 3
- Full record: [FND-360981](https://shrincs.review/findings/FND-360981/)

src/test never mentions pow_target_spacing, -signetseednode or SigNetOptions; the only custom-signet unit test sets just a challenge, and only feature_signet.py passes -signetblocktime, in two rejected startups. Seed preservation and spacing storage are unverified.

### What is happening

This concerns the node's unit tests, not SHRINCS itself. No unit test verifies either storage: src/test never mentions the stored spacing field, `-signetseednode` or the options struct, and none passes either argument to ReadSigNetArgs. The only custom-signet unit test sets just a challenge (src/test/validation_tests.cpp lines 69-75); the sanity check uses unset defaults (src/test/pow_tests.cpp lines 160-186, 208-211); the kernel C-API test builds from a challenge alone (src/test/kernel/test_kernel.cpp lines 674-679). The only `-signetblocktime` tests expect startup to fail (test/functional/feature_signet.py lines 112-113); no test anywhere sets `-signetseednode`.

### Why it matters

The combined promise — seeds preserved and the interval stored with a challenge — is verified nowhere at unit level. A version that dropped the seed copy, kept part of it, or stored an accepted interval wrongly passes every unit test read.

## FND-361110 — The -signetblocktime help and signet guide omit that -signetchallenge is required

- Severity: **informational** · Reviews: 3
- Full record: [FND-361110](https://shrincs.review/findings/FND-361110/)

src/chainparams.cpp L124-125 rejects -signetblocktime without an explicitly set -signetchallenge, but chainparamsbase.cpp L26 says only "only for custom signet networks" and doc/p2mr-pqc.md L222-238 pairs them in an example without stating the requirement.

### What is happening

This concerns the node documentation, not the signature scheme. In `src/chainparams.cpp`, lines 123-126, the reader checks `args.IsArgSet("-signetchallenge")` before accepting `-signetblocktime` and throws `-signetblocktime needs a custom signet: set -signetchallenge.` when it is missing. Neither the option description nor the guide states that an explicit challenge option is required. An operator who sets the block time while leaving the default signet challenge in place, or who reads the option description alone, learns the requirement only from the startup failure.

### Why it matters

Only as a documentation gap. The node rejects the configuration cleanly at startup and no chain rule changes. An operator following the help can choose an option the parser refuses without being told the prerequisite in advance; the startup error then supplies it.
