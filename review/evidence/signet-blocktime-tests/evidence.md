# Recorded evidence — Add tests for -signetblocktime acceptance, scoping and miner scheduling

Question: Should tests assert that an accepted -signetblocktime sets block spacing on custom signet, is ignored on other networks, and drives miner interval scheduling?

## FND-335016 — No test checks that an accepted -signetblocktime value sets the block spacing; dropping the store passes them

- Severity: **informational** · Reviews: 3
- Full record: [FND-335016](https://shrincs.review/findings/FND-335016/)

In ReadSigNetArgs, removing the one line that stores an accepted -signetblocktime leaves the node on 600 s (bitcoin-util reports 600 for -signetblocktime=150), yet the whole unit suite and the signet and tool functional tests pass: they test only the option's rejections.

### What is happening

This finding is about the SHRINCSNET node's tests, not SHRINCS itself. No pinned test starts a node or a tool with an accepted -signetblocktime and checks the spacing it gets. The only tests of the option, in test/functional/feature_signet.py, lines 111-113, check two rejections. When line 132 is removed, the node ignores the option: bitcoin-util reports 600 seconds for a requested 150. The whole unit suite and the signet and tool functional tests still pass.

### Why it matters

The code at this commit stores every accepted value correctly. But the option's one effect is unguarded, so a change that drops or misroutes the value would ship with the tests passing. Mixed with nodes that still applied it, such a build could disagree with them on difficulty; that risk is argued here, not run.

## FND-336884 — P2MR tests never start a custom signet with -signetblocktime and activation

- Severity: **informational** · Reviews: 2
- Full record: [FND-336884](https://shrincs.review/findings/FND-336884/)

Neither feature_p2mr.py nor p2mr_tests.cpp runs P2MR on a custom signet with -signetblocktime: feature_p2mr.py uses regtest and p2mr_tests.cpp uses default signet parameters; only feature_signet.py passes -signetblocktime, in two rejected startup attempts.

### What is happening

This concerns the node's test suite, not SHRINCS itself. Neither src/test/p2mr_tests.cpp nor test/functional/feature_p2mr.py instantiates a custom signet with -signetblocktime and P2MR enabled. feature_p2mr.py uses the default regtest chain with testactivationheight=p2mr@120 (lines 145-155). p2mr_tests.cpp only loops over default chain parameters (lines 271-276), with no -signetblocktime or activation height. Only two rejected startup attempts in feature_signet.py (lines 111-113) pass -signetblocktime.

### Why it matters

The documented startup combination is untested. A version that dropped the signet HandleDeploymentArgs call, skipped deployment options for a custom challenge, or ignored an accepted spacing would pass the tests I read: feature_signet.py checks only rejected values, feature_p2mr.py runs on regtest, and p2mr_tests.cpp checks default signet parameters. It would leave P2MR inactive at the documented height or use 600-second spacing.

## FND-336977 — No test starts a non-signet node with -signetblocktime, so other networks reading it would pass

- Severity: **informational** · Reviews: 2
- Full record: [FND-336977](https://shrincs.review/findings/FND-336977/)

Only feature_signet.py mentions -signetblocktime, and it runs on signet (lines 111-113). No functional or unit test starts a regtest, testnet or mainnet node with the option, so a change that made those networks read or reject -signetblocktime would pass every pinned test.

### What is happening

A search of the pinned tree finds -signetblocktime in tests only in
test/functional/feature_signet.py, lines 111-113. That test runs on signet
(line 40). Line 112 checks that -signetblocktime=150 without
-signetchallenge fails to start, and line 113 checks that
-signetblocktime=11 with a custom challenge fails to start.

No functional or unit test starts a node on another network with the
option, with a valid value such as 150 or an invalid one such as 11.

### Why it matters

If a change made another network read -signetblocktime, for example by
calling ReadSigNetArgs for regtest, or reject it at startup, every pinned
test would still pass. The documented signet-only behaviour would be
untested.

## FND-340248 — Signet miner tests never set a custom block time or exercise interval scheduling

- Severity: **informational** · Reviews: 3
- Full record: [FND-340248](https://shrincs.review/findings/FND-340248/)

The only functional test of contrib/signet/miner starts four signet nodes with default 600-second spacing and always passes --set-block-time, bypassing interval scheduling; no test asserts the miner's interval constants or options.

### What is happening

This concerns the signet miner tool and its test, not the signature scheme. test/functional/tool_signet_miner.py, lines 51-56, starts all four nodes with a challenge only, keeping the default 600-second interval. Its only generate call, lines 74-85, passes --set-block-time, which sets the block time directly and bypasses interval scheduling. The manual genpsbt and solvepsbt calls do not use the interval code. feature_signet.py, lines 111-113, only checks rejected block times, and no other functional test invokes the miner. Consequently no test runs the miner on a non-default spacing or exercises its documented interval behaviour.

### Why it matters

A miner that kept a fixed 600-second interval, used any other constant, ignored --poisson, --max-interval, --backup-delay, --standby-delay or --multiminer, or computed any interval at all would pass these tests. The documented 150-second signet cannot reveal a wrong interval, and later edits to the interval code can pass the test suite unnoticed.
