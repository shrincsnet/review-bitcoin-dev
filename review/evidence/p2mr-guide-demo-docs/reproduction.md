# Reproduction — Document demo --mine-cmd, Tripwire three-leaf path and SHRINCS state reuse

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `contrib/p2mr/demo.py`
- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:251-256` — FND-339611
- `doc/p2mr-pqc.md:244-249` — FND-339611
- `contrib/p2mr/demo.py:61-64` — FND-339611
- `contrib/p2mr/demo.py:93-99` — FND-339611
- `contrib/p2mr/demo.py:110-113` — FND-339611
- `test/functional/test_framework/crypto/shrincs.py:1764-1769` (`shrincs_sign CAUTION and its On Managing State reference`) — FND-340781
- `doc/p2mr-pqc.md:251-256` (`Demo usage`) — FND-340781
- `contrib/p2mr/demo.py:18-19` (`module docstring warning`) — FND-340781
- `test/functional/test_framework/p2mr.py:82-96` (`ShrincsKey state counter and sign`) — FND-340781
- `bip-XXXX.md:2974-3000` (`On Managing State`) — FND-340781

## Suggested fix for FND-339611

Add --mine-cmd to the example and state that when the Tripwire is tripped the script drops the two ECC leaves and spends only the three PQC leaves.

## Suggested fix for FND-340781

- Make the reference resolve: point it at the specification section by absolute URL, or copy that
  section into the user guide.
- Add one sentence to the demo warning and to the guide's demo section: a second run restarts
  every counter at zero and re-signs the same one-time leaf.
