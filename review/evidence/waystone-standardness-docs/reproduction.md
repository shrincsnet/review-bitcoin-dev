# Reproduction — Document release bounds and annex relay policy in Waystone

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/policy/policy.cpp`

## Cited source locations

- `bip-waystone.md:170-172` (`Compatibility: un-upgraded node relay and spend-standardness sentence`) — FND-373167
- `src/policy/policy.cpp:80-98` (`IsStandard(scriptPubKey) without a WITNESS_UNKNOWN arm`) — FND-373167
- `src/policy/policy.cpp:321-334` (`IsWitnessStandard (P2MR annex rejection)`) — FND-364479
- `bip-wayscript.md:248-271` (`Signature message sha_annexes and SIGHASH_ANYONECANPAY`) — FND-364479

## Suggested fix for FND-373167

Name the releases: Bitcoin Core 0.19.0 and later relay such payments by default, while earlier releases treat them as non-standard outputs and do not relay them.

## Suggested fix for FND-364479

Add a clear standardness note in Wayscript or Waystone recommending that relay nodes reject P2MR annexes as non-standard until annex semantics are formally defined, matching the existing check in `IsWitnessStandard`.
