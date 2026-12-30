# Recorded evidence — Reject non-integer getblockcount replies in the P2MR demo script

Question: Should contrib/p2mr/demo.py stop with an error when getblockcount returns something other than an integer, such as NaN or Infinity?

## FND-336877 — demo.py next_block returns at once on NaN height replies and never returns on Infinity

- Severity: **low** · Reviews: 3
- Full record: [FND-336877](https://shrincs.review/findings/FND-336877/)

contrib/p2mr/demo.py parses bitcoin-cli output with json.loads, which accepts the non-standard tokens NaN and Infinity. NaN is never equal to itself, so next_block returns at once although no block arrived; Infinity equals itself, so the wait never ends while replies stay Infinity.

### What is happening

Python's json.loads accepts the non-standard tokens NaN, Infinity and
-Infinity and returns the corresponding floats. Nothing checks that the
height is an integer.

- NaN is not equal to itself. If the replies are NaN, the stored height is
  NaN and the first comparison is false, so next_block returns at once,
  although no block arrived.
- Infinity equals Infinity, and -Infinity equals -Infinity. If every reply is
  Infinity, the loop never ends.
- If only one of the two replies is Infinity, the values differ and the wait
  ends early.

### Why it matters

The script can continue before its funding or spends are in a block, or hang
in the wait. Only the contrib demonstration script is affected, and only when
the command named by --cli returns non-standard JSON. bitcoin-cli itself
prints an integer.
