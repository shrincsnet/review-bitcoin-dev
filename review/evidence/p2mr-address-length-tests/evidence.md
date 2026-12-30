# Recorded evidence — Add witness v2 program-length boundary tests for P2MR addresses

Question: Should the unit tests cover version-2 witness programs of 2, 31, 33 and 40 bytes, and a full signet P2MR address vector, so a loosened 32-byte check is caught?

## FND-336741 — P2MR unit tests check only a 20-byte non-32-byte case, leaving 31/33/40 untested

- Severity: **informational** · Reviews: 1
- Full record: [FND-336741](https://shrincs.review/findings/FND-336741/)

No P2MR test verifies all three HRPs: feature_p2mr.py checks a bcrt1z prefix and p2mr_tests.cpp one bc1z literal; generic key-io vectors pin the shared HRP path. The only non-32-byte check is a 20-byte Solver row, so a lower bound of 32 bytes passes all tests and labels 33/40-byte v2 programs P2MR.

### What is happening

The address test uses one mainnet literal and re-encodes it (src/test/p2mr_tests.cpp lines 234-249). Its only non-32-byte case sends a 20-byte script to Solver, expecting WITNESS_UNKNOWN (line 251); lengths 2, 31, 33 and 40 are never used, and ExtractDestination is never called on them. The functional test runs only on regtest and checks a bcrt1z prefix (test/functional/feature_p2mr.py lines 491-492); its Tripwire check round-trips one address (lines 564-566). The unit Tripwire loop creates signet parameters but checks only the script and activation height (src/test/p2mr_tests.cpp lines 271-276), never an address.

### Why it matters

A plausible Solver change from an exact 32-byte test to a lower bound of 32 bytes would pass existing tests while classifying 33- and 40-byte version-2 programs as P2MR, changing the output type the document reserves for 32 bytes. The missing signet vector is not itself a finding: generic key-io vectors exercise the shared encoder on signet.
