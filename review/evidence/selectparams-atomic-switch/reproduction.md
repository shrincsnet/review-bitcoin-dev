# Reproduction — Make SelectParams leave global state unchanged when chain parameter creation fails

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/chainparams.cpp`

## Cited source locations

- `src/chainparams.cpp:107-135` — FND-336875
- `src/chainparams.cpp:145-150` — FND-336875
- `src/chainparams.cpp:184-188` — FND-336875

## Suggested fix for FND-336875

Build the chain parameters before changing global state, then call SelectBaseParams and assign them only after construction succeeds; or restore the previous base parameters and configuration network on failure.
