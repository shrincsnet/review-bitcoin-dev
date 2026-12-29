# Reproduction — Correct numbers, examples and citations in doc/p2mr-pqc.md

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 context cited by GRV-062344`) — FND-128187
- `doc/p2mr-pqc.md:32-39` (`Output and address`) — FND-135199
- `src/addresstype.cpp:94-99` (`ExtractDestination`) — FND-135199
- `src/kernel/chainparams.cpp:190-190` (`CMainParams bech32_hrp`) — FND-135199
- `src/kernel/chainparams.cpp:310-310` (`CTestNetParams bech32_hrp`) — FND-135199
- `src/kernel/chainparams.cpp:423-423` (`CTestNet4Params bech32_hrp`) — FND-135199
- `src/kernel/chainparams.cpp:469-469` (`SigNetParams`) — FND-135199
- `src/kernel/chainparams.cpp:578-578` (`SigNetParams bech32_hrp`) — FND-135199
- `src/kernel/chainparams.cpp:686-686` (`CRegTestParams bech32_hrp`) — FND-135199
- `doc/p2mr-pqc.md:167-205` (`Schnorr signatures over P-521 and The Tripwire`) — FND-153379
- `src/kernel/chainparams.cpp:136-136` (`consensus.nPowTargetSpacing = 10 * 60`) — FND-153379
- `doc/p2mr-pqc.md:167-182` — FND-149003
- `doc/p2mr-pqc.md:300-319` — FND-149003
- `doc/p2mr-pqc.md:25-28` — FND-149003
- `src/crypto/p521.cpp:109-112` — FND-149003

## Suggested fix for FND-128187

Change the printed decimal 632,268,562,674 to 632,268,562,782 while keeping the factor list d = 2 * 3 * 19^2 * 97 * 3009341 and the rounded Cheon cost 2^203.40.

## Suggested fix for FND-135199

Encode both programs again with `tb` and recompute each checksum. Simply deleting one digit leaves a checksum for the old prefix.

## Suggested fix for FND-153379

Restrict the entry's core-result summary to `arXiv:2612.13694v1`'s 256-bit `secp256k1` results, and label any P-521 figure as an extrapolation (`~78–96` seconds per addition via `~27–33` quantumly networked cloned-priming machines under the same 15-microsecond baseline).

## Suggested fix for FND-149003

One sentence in the limits list: a leaf's P-521 key is for leaf signatures only and must not be reused in another protocol, because the twist is not of prime order, and key agreement that skips the on-curve check leaks part of the key.
