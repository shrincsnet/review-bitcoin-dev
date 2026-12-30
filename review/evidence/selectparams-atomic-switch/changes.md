# Changes and sources — Make SelectParams leave global state unchanged when chain parameter creation fails

SelectParams calls SelectBaseParams before CreateChainParams. If ReadSigNetArgs throws on a bad -signetblocktime, base parameters and the config network are already switched to signet while globalChainParams keeps its old value. The fix builds the chain parameters first and commits global state only after construction succeeds.

| File | Reason | Findings |
| --- | --- | --- |
| `src/chainparams.cpp` | If creating the chain parameters throws, SelectParams now switches the base parameters back to the network of the still-active chain parameters and rethrows, so the two selections agree. | [FND-336875](https://shrincs.review/findings/FND-336875/) |