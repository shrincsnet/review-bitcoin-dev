# Recorded evidence — Skip --mine-cmd in the P2MR demo when a block has already arrived

Question: Should the P2MR demo's next_block() avoid running --mine-cmd when a new block already arrived after the step's broadcasts?

## FND-333369 — The script's next_block runs --mine-cmd even when a block already arrived

- Severity: **low** · Reviews: 2
- Full record: [FND-333369](https://shrincs.review/findings/FND-333369/)

At the pinned demo script, next_block() reads the height at line 77 and runs --mine-cmd at line 79 without checking whether a block already arrived. If one did, the command mines another block and line 80 exits immediately. Low-severity script deviation, distinct from the extra-wait case.

### What is happening

This concerns the script, not the node. next_block() runs the command given to --mine-cmd without comparing against the height from before the step's transactions were broadcast. If a block that already contains those transactions arrived before next_block() is called, line 77 records that newer height, line 79 still runs --mine-cmd and makes another block, and line 80 exits at once because the height changed. Nothing checks whether the block the step needed is already present before the command runs.

### Why it matters

Only someone running the script is affected, and no consensus, signature, or key rule is at risk. When a block from another source confirms the step before the call, the script still runs the supplied mine command and adds an unneeded block, advancing the saved height one block beyond what the step requires and spending the command's work.
