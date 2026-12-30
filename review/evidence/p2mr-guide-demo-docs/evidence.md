# Recorded evidence — Document demo --mine-cmd, Tripwire three-leaf path and SHRINCS state reuse

Question: Should the P2MR guide document --mine-cmd, the tripped-Tripwire leaf set, and the SHRINCS state-reuse warning, with a resolvable state-management reference?

## FND-339611 — Guide omits demo's --mine-cmd option and tripped-Tripwire three-leaf path

- Severity: **informational** · Reviews: 2
- Full record: [FND-339611](https://shrincs.review/findings/FND-339611/)

doc/p2mr-pqc.md lines 251-256 match the script's --cli invocation and five leaf types, but never mention --mine-cmd and never state that a tripped Tripwire drops the two ECC leaves, leaving three PQC leaves to fund and spend.

### What is happening

The guide does not match two parts of contrib/p2mr/demo.py. Lines 63-64 define a required --cli and an optional --mine-cmd, but the guide never mentions --mine-cmd. Lines 110-113 delete the two ECC signers when the Tripwire has tripped, leaving three PQC leaves, yet the guide's description and example do not mention that state. The five leaf types and the --cli invocation it gives match lines 93-99 and 63.

### Why it matters

An operator sent to this guide by the script's own docstring for usage, and arranging a trip with the test key the same guide describes at lines 244-249, is not told that the script then funds and spends three leaves rather than five, nor that --mine-cmd exists to make the block the script waits for.

## FND-340781 — The node's pointer to the SHRINCS state rules is a dangling anchor

- Severity: **informational** · Reviews: 3
- Full record: [FND-340781](https://shrincs.review/findings/FND-340781/)

No node-pinned text says a demo.py rerun reuses the stateful leaf, and doc/p2mr-pqc.md never mentions the counter. The signer's CAUTION sends callers to [On Managing State](#on-managing-state), a token that occurs once in the pin and resolves to no section; those rules live only in PIN-R4-bip.

### What is happening

The signer's caution at `crypto/shrincs.py` lines 1764-1769 says that signing different messages
with the same state counter is unsafe, and tells the caller to follow a section named "On Managing
State". No such section exists: the fragment `on-managing-state` occurs once in the commit's 2,936
text files, on that line, and the user guide `doc/p2mr-pqc.md` has no heading about state and
never mentions a counter, a rerun or leaf selection. A second run re-signs the same one-time leaf.

### Why it matters

Not as a code defect: no validation, policy or interpreter behaviour changes, and the caution
still says that counter reuse is unsafe. As documentation it matters: the sole reference to the
rules is broken, the demo restarts its counters every run, and a reader cannot recover
the rules from this repository.
