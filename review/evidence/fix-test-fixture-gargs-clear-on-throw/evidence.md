# Recorded evidence — Clear gArgs at the start of BasicTestingSetup so a constructor throw cannot poison later tests

Question: Should BasicTestingSetup clear the global argument manager before parsing chain options, so that a throw in its constructor does not abort or deadlock the following test cases?

## FND-345201 — A throw out of BasicTestingSetup's constructor skips the gArgs clear; the next cases abort, then deadlock

- Severity: **low** · Reviews: 2
- Full record: [FND-345201](https://shrincs.review/findings/FND-345201/)

A chain-parameter option the readers refuse, given to test_bitcoin after --, makes the fixture constructor throw before its gArgs clear; the next case then aborts at the duplicate-registration assertion in AddArg while holding cs_args, and the case after that deadlocks on that lock.

### What is happening

That clear happens only if the constructor finished. A malformed `-vbparams`, `-testactivationheight` or
`-testp2mrtripwirekey` makes :234 throw, so the first case fails and nothing is cleared. The next case registers
over the populated manager and aborts at the assertion, blaming a case that did nothing wrong. The framework
catches that abort on the same thread without unwinding, so the lock is never released; the third case takes the
same non-recursive mutex again at setup_common.cpp:175 and waits, single-threaded, for a lock it holds itself.

### Why it matters

Not for any node: bitcoind refuses all three options with their own messages. It matters for whoever steers these
tests with options: a mistyped option becomes an assertion inside the argument manager, blamed elsewhere, and by
hand a process that must be killed. Under `ctest`, which passes `--catch_system_error=no`, it aborts instead.
