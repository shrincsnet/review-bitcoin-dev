# Reproduction — Add tests for -signetblocktime acceptance, scoping and miner scheduling

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/data/util/bitcoin-util-test.json`

## Cited source locations

- `src/chainparams.cpp:123-133` (`ReadSigNetArgs: -signetblocktime checks and the store at L132`) — FND-335016
- `src/kernel/chainparams.cpp:521-522` (`SigNetParams: nPowTargetSpacing = options.pow_target_spacing.value_or(600)`) — FND-335016
- `doc/p2mr-pqc.md:222-240` — FND-336884
- `src/chainparams.cpp:123-134` — FND-336884
- `src/chainparams.cpp:26-54` — FND-336884
- `src/kernel/chainparams.cpp:521-535` — FND-336884
- `test/functional/feature_p2mr.py:145-155` — FND-336884
- `test/functional/feature_p2mr.py:83` — FND-336884
- `test/functional/feature_p2mr.py:667-671` — FND-336884
- `src/test/p2mr_tests.cpp:271-276` — FND-336884
- `src/chainparams.cpp:123-133` (`ReadSigNetArgs reads -signetblocktime`) — FND-336977
- `src/chainparams.cpp:160-179` (`CreateChainParams calls ReadSigNetArgs only for signet`) — FND-336977
- `doc/p2mr-pqc.md:222-239` — FND-340248
- `src/chainparams.cpp:123-133` — FND-340248
- `src/kernel/chainparams.cpp:521-522` — FND-340248
- `src/consensus/params.h:134-140` — FND-340248

## Suggested fix for FND-335016

Add a case to test/functional/data/util/bitcoin-util-test.json that runs getchainparams with a custom challenge and -signetblocktime=150 and expects target_spacing 150 and a retarget interval of 8064. A second case at 1 or 1209600 would also fix the accepted bounds.

## Suggested fix for FND-336884

Add a test that starts or constructs a custom signet with -signetchallenge, an accepted -signetblocktime such as 150, and -testactivationheight=p2mr@1. Assert activation height 1, spacing 150 seconds (interval 8,064 blocks), and activation at that height. This can be a unit test with a local argument set or a signet functional test.

## Suggested fix for FND-336977

Add a test that starts a regtest node with -signetblocktime=150 and with
-signetblocktime=11, and checks that it starts and that the chain
parameters, such as the difficulty or the target spacing, are unchanged.

## Suggested fix for FND-340248

Add a generate run without --set-block-time on a custom signet started with an accepted signetblocktime, such as 150, and assert that block times follow the configured interval. Cover --poisson, --max-interval, the first-block backdating, and the multiminer and delay options.
