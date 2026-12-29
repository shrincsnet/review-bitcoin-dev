# Recorded evidence — Harden contrib/p2mr/demo.py checks and block waiting

Question: Should demo.py refuse to run on value-bearing chains, fail reliably on unconfirmed spends, and wait for blocks without a race?

## FND-329719 — demo.py uses assert for its confirmation check, which python -O removes

- Severity: **low** · Reviews: 2
- Full record: [FND-329719](https://shrincs.review/findings/FND-329719/)

At the pinned commit, contrib/p2mr/demo.py line 145 is the only confirmation check and is a Python assert. Under python3 -O, -OO or PYTHONOPTIMIZE it is removed, so line 146 prints that all spends are in a block and exits 0 even at 0 or negative confirmations.

### What is happening

This is about the demonstration script, not the node's consensus rules. Line 145 uses Python's assert statement. When Python runs with optimisation enabled (python3 -O, python3 -OO, or PYTHONOPTIMIZE set), assert statements are omitted, so the comparison confirmations >= 1 is never made. Line 144 still reads confirmations, but line 146 then prints that all spends are in a block and the script exits zero even when a spend has zero or negative confirmations, for example left out of the awaited block or evicted after a Tripwire trip.

### Why it matters

Anyone who runs or wraps the demonstration with the optimisation flag or environment variable set gets a false success line and a zero exit status for a run whose spends did not all confirm. The documented invocation does not pass the flag, but an operator command or environment setting can. No consensus rule, signature check, or node behaviour is affected.

## FND-330047 — demo.py next_block waits for an extra block when the tip advances before its height read

- Severity: **low** · Reviews: 3
- Full record: [FND-330047](https://shrincs.review/findings/FND-330047/)

contrib/p2mr/demo.py next_block() reads getblockcount at line 77 after the funding and spend broadcasts. A block mined before that read is adopted as the baseline, so line 80 waits for an additional block, stalling the demo on slow chains or against an external miner waiting for the script.

### What is happening

This is about the demonstration script, not the node's consensus rules. next_block() reads its height after the last broadcast. If a block mines the broadcast transactions between that broadcast and line 77, the height read at line 77 already includes the block, so the loop at line 80 waits for a further block although the transactions are already in a block.

### Why it matters

Only someone running the demonstration on a test chain is affected. On signet or another slow chain the script waits for an extra block after its transactions have confirmed. If an external miner produces one block when it sees the printed line and then waits for the script to continue, both sides wait for another block. No node, consensus, or signature rule is affected.

## FND-330084 — contrib/p2mr/demo.py lacks a runtime chain check to prevent running with fixed keys on mainnet

- Severity: **low** · Reviews: 3
- Full record: [FND-330084](https://shrincs.review/findings/FND-330084/)

In contrib/p2mr/demo.py lines 83-92, the script checks only getp2mrtripwireinfo()['active'] and never queries getblockchaininfo()['chain'], relying solely on a docstring warning (lines 18-19) to prevent running with publicly known hardcoded test keys on a value network.

### What is happening

This finding is about the standalone script contrib/p2mr/demo.py, not the SHRINCS scheme itself. The script never queries getblockchaininfo to check which chain it is talking to, so if P2MR is active on mainnet or another value network, it proceeds to send funds to publicly known test keys.

### Why it matters

Relying only on a docstring warning instead of a runtime check leaves users unprotected against accidentally pointing the demo at a node holding real funds where P2MR is active.
