# Reproduction — Persist a lock upgraded from temporary to persistent in lockunspent

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:306-308` (`Limits: what the node wallet does`) — FND-128162

## Suggested fix for FND-128162

When a lock is repeated with `persistent=true`, set the stored flag to persistent (assign instead of `emplace`), or erase the database record on every unlock regardless of the flag. A test that locks temporarily, then persistently, unlocks and reloads would keep it that way.
