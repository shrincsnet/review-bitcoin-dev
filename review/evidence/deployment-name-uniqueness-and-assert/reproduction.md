# Reproduction — Harden buried-deployment handling with an assert and a name-uniqueness test

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/kernel/chainparams.cpp`
- `src/test/p2mr_tests.cpp`

## Cited source locations

- `src/kernel/chainparams.cpp:78-104` — FND-275659
- `src/kernel/chainparams.h:139-144` — FND-275659
- `src/kernel/chainparams.h:166-183` — FND-275659
- `src/deploymentinfo.cpp:18-36` — FND-275659
- `src/consensus/params.h:26-38` — FND-275659
- `src/deploymentinfo.cpp:18-54` — FND-275296
- `src/consensus/params.h:26-38` — FND-275296
- `src/consensus/params.h:153-170` — FND-275296
- `src/chainparams.cpp:26-46` — FND-275296
- `src/kernel/chainparams.cpp:78-104` — FND-275296
- `src/rpc/blockchain.cpp:1331-1344` — FND-275296
- `src/rpc/blockchain.cpp:1535-1546` — FND-275296
- `test/functional/feature_p2mr.py:146-157` — FND-275296
- `test/functional/feature_p2mr.py:484-488` — FND-275296
- `test/functional/feature_p2mr.py:667-671` — FND-275296
- `src/test/p2mr_tests.cpp:255-287` — FND-275296
- `doc/p2mr-pqc.md:222-240` — FND-275296

## Suggested fix for FND-275659

Add assert(ValidDeployment(dep)) before the switch in CChainParams::ApplyDeploymentOptions (src/kernel/chainparams.cpp, lines 83-103), matching DeploymentName and the deployment-status helpers, so an out-of-range key aborts in assertion-enabled builds instead of being ignored.

## Suggested fix for FND-275296

Add a unit test that visits every valid buried deployment, asserts the returned names are pairwise distinct, and asserts the lookup maps each returned name back to that deployment. Defining the names once and deriving both functions from one table would let a static assertion reject duplicates.
