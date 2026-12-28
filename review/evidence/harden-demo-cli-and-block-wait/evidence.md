# Recorded evidence — Harden P2MR demo RPC wrapper and block-wait loop

Question: Should contrib/p2mr/demo.py validate --cli, handle string-valued RPC results, and wait strictly for the chain height to exceed the starting height?

## FND-270811 — demo.py next_block exits early when a reorg lowers the tip height

- Severity: **low** · Reviews: 4
- Full record: [FND-270811](https://shrincs.review/findings/FND-270811/)

At PIN-R4-net-node, contrib/p2mr/demo.py line 80 uses getblockcount() == height, so a reorganisation that lowers the tip from H to H-1 makes next_block() return at H-1 instead of waiting. Unlike FND-006092, this is the height-decrease case, not a one-block advance or unbounded wait.

### What is happening

This is about the demonstration script, not the node's consensus rules. The loop exits when the tip height is lower as well as when it is higher. If a reorganisation drops the tip from H to H-1 while the script waits, getblockcount is no longer equal to H, so next_block returns immediately at H-1 instead of waiting for a block. The script then proceeds to its send or confirmation step at the wrong height.

### Why it matters

Only developers running contrib/p2mr/demo.py on a test chain can be affected. On a height-decreasing reorganisation during either wait, the script can broadcast spends before the funding transactions are mined or fail the confirmation assertion at lines 141-146, instead of continuing to wait. No node or signature rule is weakened.

## FND-287823 — demo.py next_block returns at once when the height reply changes type

- Severity: **low** · Reviews: 3
- Full record: [FND-287823](https://shrincs.review/findings/FND-287823/)

contrib/p2mr/demo.py lines 67-81 never check that getblockcount returned a number. If one reply is the number 100 and the next is the text form of 100, the equality wait ends at once although no block arrived, so the script proceeds before its funding or spends are in a block.

### What is happening

This is about the demonstration script, not the node rules. Nothing checks that a height reply is a number. If the first reply is the number 100 and a later reply is the same digits as text, the two values are not equal, so the wait ends at once even though the height never changed and no block arrived.

### Why it matters

Only someone running this demonstration through a wrapper that changes the reply type is affected. The script then proceeds before its payments are in a block, so a later step can fail or its final confirmation check can fail. No signature or node rule is weakened.

## FND-274825 — cli() turns an all-decimal 64-character txid into an integer, crashing at line 121

- Severity: **low** · Reviews: 3
- Full record: [FND-274825](https://shrincs.review/findings/FND-274825/)

Yes. A 64-character all-decimal txid starting with 1-9 is valid JSON output, so json.loads() in cli() returns an int and int(txid, 16) at line 121 raises TypeError. A leading zero falls back to text; sendrawtransaction's txid never reaches line 121.

### What is happening

This is about the demonstration script, not the node. If sendtoaddress prints a 64-character hex txid made only of digits whose first digit is 1 to 9, the output is a valid JSON number, so json.loads returns an integer and line 121 raises TypeError. A leading zero or a letter makes json.loads fail and the text fallback returns a string. The sendrawtransaction txid at line 138 also becomes an integer, but it is only passed through str() later and never reaches line 121.

### Why it matters

A developer running the demonstration gets an unhandled TypeError after the funding payment was broadcast, so the script stops partway. No consensus rule, signature check, or key is affected; a random 256-bit txid has this form with probability about 7.8e-14.

## FND-274970 — demo.py runs RPC method names from PATH when --cli is empty and repeats rpcpassword in process arguments

- Severity: **low** · Reviews: 3
- Full record: [FND-274970](https://shrincs.review/findings/FND-274970/)

At PIN-R4-net-node, contrib/p2mr/demo.py requires --cli but never checks it is non-empty: an empty or blank value makes cli() run the RPC method name itself as a program found on PATH. A -rpcpassword option inside --cli is also repeated in the argument list of every bitcoin-cli child process.

### What is happening

This is about the demonstration script, not the node's consensus rules.
Required only means the option must be present. An empty or blank value
splits to no words at all, so the method name itself becomes the program
that is run, looked up on the search path, instead of the script stopping
with a usage error. Separately, a password option written inside --cli is
copied into the argument list of every child process the script starts.

### Why it matters

Only someone running the demonstration script is affected, and they supply
the option themselves. Still, a wrapper that passes an empty value by
mistake runs whatever program of that name the search path finds first,
and a password in --cli can be read from process listings by other local
users on systems that expose them, again on every call.
