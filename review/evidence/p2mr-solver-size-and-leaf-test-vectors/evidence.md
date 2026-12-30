# Recorded evidence — Add P2MR tests for oversized v2 programs and unknown leaf versions with edge-case scripts

Question: Should the P2MR tests cover v2 witness programs of 33 and 40 bytes and unknown leaf versions 0xc0/0xc6 carrying oversized pushes or OP_RETURN?

## FND-336530 — No test catches Solver calling a v2 program over 32 bytes P2MR; the other-sizes check tries only 20 bytes

- Severity: **informational** · Reviews: 3
- Full record: [FND-336530](https://shrincs.review/findings/FND-336530/)

Loosening Solver's P2MR size test from exactly 32 bytes to 32 or more makes decodescript call 33- and 40-byte v2 programs witness_v2_p2mr and lets their spends past the early nonstandard-input check, yet all 140 unit suites and seven functional tests pass.

### What is happening

This finding is about the SHRINCSNET node's tests, not SHRINCS itself. The check under that comment tries one size, 20 bytes, below the boundary. No pinned test uses a version 2 program longer than 32 bytes. If line 170 is changed to accept 32 bytes or more, decodescript calls 33- and 40-byte programs P2MR, and relay stops refusing their spends at the early nonstandard-input check, refusing them later instead. The whole unit suite and seven functional tests still pass, and the compiler gives no warning.

### Why it matters

The code at this commit is right for every length checked, and consensus and policy have their own exact size checks. But the line that decides which outputs the node calls P2MR is unguarded, so a later change there would ship with the tests green, and the node would label outputs that anyone can spend as P2MR. That risk is argued, not run.

## FND-341452 — P2MR tests never pair unknown leaf versions 0xc0 or 0xc6 with oversized pushes or invalid opcodes

- Severity: **informational** · Reviews: 2
- Full record: [FND-341452](https://shrincs.review/findings/FND-341452/)

feature_p2mr.py spends the unknown leaf versions 0xc0 and 0xc6 only with a one-byte OP_0 script; no test puts a large push or OP_RETURN in an unknown-leaf script. A size-limit or opcode-parse check before the leaf-version check would pass every P2MR test yet reject a consensus-valid spend.

### What is happening

This concerns the node's P2MR tests, not the signature scheme. The functional test defines its only unknown-leaf scripts at lines 262-263 as the single byte OP_0 and spends them at lines 468-469; the two matching vectors carry the same one-byte script. No test places a push over 520 bytes or an opcode that fails when run, such as OP_RETURN, in an unknown-leaf script.

### Why it matters

A verifier that enforced the 520-byte element limit, or that parsed the script, before the unknown-leaf-version check would pass every existing P2MR test, because the one-byte OP_0 script has no large push and no failing opcode, yet reject a spend the interpreter accepts: an unknown-leaf script carrying a 521-byte push or OP_RETURN. The rule "valid without running the script" is therefore untested for script content beyond one empty push.
