# Recorded evidence — Make SelectParams leave global state unchanged when chain parameter creation fails

Question: Should SelectParams construct the chain parameters before switching base parameters, so a bad -signetblocktime cannot leave the two selections disagreeing?

## FND-336875 — SelectParams leaves base parameters switched to signet when -signetblocktime throws

- Severity: **low** · Reviews: 1
- Full record: [FND-336875](https://shrincs.review/findings/FND-336875/)

SelectParams calls SelectBaseParams before CreateChainParams. A bad -signetblocktime throws in ReadSigNetArgs after base parameters and the config network are switched to signet, while globalChainParams stays at its previous value or null; a caller that catches sees the two selections disagree.

### What is happening

This is about the node implementation, not the signature scheme. When CreateChainParams throws, the assignment at line 187 does not run, so base parameters and the configuration network stay switched to signet while Params() keeps the previous chain parameters, or an unset pointer on first selection. BaseParams() then reports the signet data directory and RPC port 38332 while Params() reports another chain or asserts.

### Why it matters

A caller that catches the exception and continues, such as a test, an embedding program or a helper script, finds data-directory lookup and base parameters on signet while Params() keeps the previous chain. Every supplied startup path exits after the exception. No consensus, key or signature property is affected.
