# Reproduction — Qualify the block CPU worst-case figures in the P2MR PQC doc

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:71-75` (`same validation weight budget of 50 units per signature check`) — FND-094809
- `src/script/interpreter.cpp:414-431` (`EvalChecksigP2MR 50-unit debit`) — FND-094809
- `src/script/interpreter.cpp:819-828` (`OP_2DUP`) — FND-094809
- `src/script/interpreter.cpp:2278-2292` (`P2MR leaf validation weight init`) — FND-094809
- `doc/p2mr-pqc.md:309-314` (`P-521 verification cost and validation weight note`) — FND-096033
- `doc/p2mr-pqc.md:71-74` (`same validation weight budget of 50 units per signature check`) — FND-096033
- `src/script/interpreter.cpp:467-476` (`EvalChecksigTapscript validation-weight debit`) — FND-096033
- `src/script/interpreter.cpp:2230-2235` (`TAPSCRIPT m_validation_weight_left init`) — FND-096033
- `src/script/interpreter.cpp:422-431` (`EvalChecksigP2MR validation-weight debit`) — FND-096033
- `src/script/interpreter.cpp:2285-2291` (`P2MR_ECC m_validation_weight_left init`) — FND-096033

## Suggested fix for FND-094809

Qualify the 28 to 377 times bound as distinct-signature packing. State the repeated-check case separately: one stored signature, 50 units per check, about 80000 checks per block.

## Suggested fix for FND-096033

Keep 1,550 against 2.40 seconds. Relabel 2,015 as equalizing to distinct 64-byte signatures. Record that reuse packing already reaches about 80,000 hybrid checks under the present 50-unit rule.
