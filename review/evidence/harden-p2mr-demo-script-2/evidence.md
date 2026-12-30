# Recorded evidence — Harden P2MR demo script: strict block-count parsing and mine-cmd cleanup

Question: Should contrib/p2mr/demo.py reject non-integer getblockcount replies and clean up its --mine-cmd child process on termination?

## FND-340539 — demo.py next_block treats JSON true and numeric 1 as the same height

- Severity: **low** · Reviews: 2
- Full record: [FND-340539](https://shrincs.review/findings/FND-340539/)

Yes. json.loads returns True for JSON true and 1 for numeric 1, and Python bool subclasses int so True == 1. With no type check at contrib/p2mr/demo.py lines 67-81, a wrapper reply sequence of true and 1 keeps the equality wait true, so next_block() keeps polling even though true is not a height.

### What is happening

This is about the demonstration script, not the node. json.loads turns JSON true into Python True and numeric 1 into integer 1; because bool subclasses int in Python, True == 1 is true. Lines 76-81 apply no type check, so a wrapper that returns true for one height reply and 1 for another leaves the equality comparison true and the loop keeps waiting even though a boolean is not a block height.

### Why it matters

Only an operator whose --cli wrapper returns JSON true for getblockcount is affected. The script then accepts the boolean as height 1 and, if later replies remain true or 1 without a new block, polls forever with no error or diagnostic. No node, consensus, signature, or key rule is affected.

## FND-340561 — demo.py leaves the --mine-cmd child running when only the Python process is terminated

- Severity: **low** · Reviews: 2
- Full record: [FND-340561](https://shrincs.review/findings/FND-340561/)

In contrib/p2mr/demo.py, next_block() calls --mine-cmd with shell=True and no start_new_session or signal handler. On Linux, SIGTERM to only the Python PID leaves the shell and command running; SIGINT or SIGTERM to the shared process group kills them. The demo does no cleanup.

### What is happening

This finding is about the demonstration script, not the node or the SHRINCS scheme. The script launches the command in the same process group as itself and installs no termination handler, forwarding or cleanup. If the demo's Python process alone is terminated while the command is running, the shell and command keep running after the demo exits; they are stopped only when the signal reaches the whole process group, as a terminal interrupt does. Once the command has returned and the script is polling, it has already been waited for, so no command process remains.

### Why it matters

Only someone running the demonstration script is affected, and no consensus, signature or key rule is at risk. A wrapper or supervisor that stops only the Python process leaves the mining command running, so a later run can overlap it and the command can keep using the node or system resources.
