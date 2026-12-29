# Recorded evidence — Document option constraints and fix the CHECKSIGADD comment

Question: Should the help text for -signetblocktime and -testp2mrtripwirekey, and the OP_CHECKSIGADD comment, state their real constraints?

## FND-291755 — The custom signet example does not state that signetblocktime must divide two weeks

- Severity: **informational** · Reviews: 3
- Full record: [FND-291755](https://shrincs.review/findings/FND-291755/)

doc/p2mr-pqc.md shows signetblocktime=150 with no range or divisibility rule, while the node only accepts a positive number of seconds dividing two weeks and refuses other values at startup.

### What is happening

This is about the node's signet setup document, not the SHRINCS scheme itself. The node accepts only a positive number of seconds, no more than two weeks, that divides two weeks exactly, and refuses to start otherwise. The document never says this, so an operator who adapts the example to, say, eleven minutes learns the rule only from the startup error.

### Why it matters

Only a little. The example value itself is accepted, and the startup error states the rule plainly, so the cost is a refused start and a corrected setting. No chain rule changes.

## FND-276037 — -signetblocktime help omits the two-week divisor and range requirement

- Severity: **informational** · Reviews: 3
- Full record: [FND-276037](https://shrincs.review/findings/FND-276037/)

src/chainparamsbase.cpp line 26 gives the default and two-week retarget period but omits the parser's rule that the value lie in 1..1209600 and divide 1209600. Picking 250 or 1000 seconds is rejected at startup; the example 150 divides 1209600 (8064 blocks) and is accepted.

### What is happening

The description omits the value limits and the whole-block requirement that the parser enforces. It gives the default and says the difficulty adjusts every two weeks' worth of blocks, but it does not say the interval must be at most two weeks or divide two weeks into whole blocks. An operator choosing a custom-signet interval from the description alone can pick a value such as 250 or 1,000 seconds that the parser rejects at startup.

### Why it matters

An operator configuring a custom signet from the option description can select a spacing the node refuses to start with, learning the rule only from the startup error. This is a documentation defect on a custom-signet option: it changes no consensus, key, or validation behavior. The example value 150 seconds in doc/p2mr-pqc.md line 232 is valid because it divides 1,209,600 evenly into 8,064 blocks.

## FND-271539 — Tripwire key help text and docs omit datadir UTXO marker persistence and CLI consensus warning

- Severity: **informational** · Reviews: 3
- Full record: [FND-271539](https://shrincs.review/findings/FND-271539/)

At d8b78453, doc/p2mr-pqc.md L249 states -testp2mrtripwirekey changes consensus rules, but src/chainparamsbase.cpp L19 CLI help omits any consensus-split warning, and neither text warns that changing the key on an existing datadir after tripping does not clear the persisted marker coin.

### What is happening

This finding is about the SHRINCSNET node documentation, not the SHRINCS scheme itself. First, the command-line help text omits that changing this flag alters consensus rules, so a user reading `--help` alone is not warned that nodes with different keys or no key will follow different consensus rules once the Tripwire trips. Second, neither the guide nor the help text warns that tripping stores a marker coin in the chain state, so changing the flag on an existing data directory does not clear the tripped state.

### Why it matters

Testers relying on `--help` or changing the flag on an existing data directory after tripping can hit unexpected chain splits or stuck ECC-disabled state that looks like a consensus bug.

## FND-163282 — OP_CHECKSIGADD comment claims Tapscript only while the guard also admits P2MR leaves

- Severity: **informational** · Reviews: 4
- Full record: [FND-163282](https://shrincs.review/findings/FND-163282/)

interpreter.cpp L1200 says OP_CHECKSIGADD is only available in Tapscript, but L1201 rejects only BASE and WITNESS_V0 and therefore admits TAPSCRIPT, P2MR_PQC and P2MR_ECC. Solver and descriptor inference handle only 32-byte Taproot multi_a; no code defect.

### What is happening

This is about bitcoin-dev, not SHRINCS itself. The comment contradicts its guard: `OP_CHECKSIGADD` is accepted in both P2MR leaf versions. Separately, `MultiADescriptor` (`descriptor.cpp` lines 1395-1428) emits 32-byte x-only `multi_a` scripts and `MatchMultiA` (`solver.cpp` lines 108-140) requires a first byte of 32, so `Solver` returns `NONSTANDARD` for a P2MR_PQC threshold script with 49-byte `0x01`-prefixed keys. P2MR leaf scripts are witness scripts, not scriptPubKeys, and this tree has no P2MR descriptor inference, so that is not a misclassification. The actionable defect is the wrong comment.

### Why it matters

An implementer could conclude P2MR leaves do not support `OP_CHECKSIGADD`, although the interpreter accepts it in both P2MR leaf versions. No execution, consensus or interoperability behaviour changes; the code is correct and only the comment is wrong.
