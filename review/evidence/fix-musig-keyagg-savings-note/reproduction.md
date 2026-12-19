# Reproduction — Fix KeyAgg multiplication-savings claim for repeated second keys

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Pinned document range cited by GRV-069447`) — FND-104749

## Suggested fix for FND-104749

Replace the fixed one-multiplication and one-over-u claims with multiplicity m and m over u (where m is the count of entries equal to the second distinct key, reducing to one over u only for unique-key lists), and fix one over ten to ten percent.
