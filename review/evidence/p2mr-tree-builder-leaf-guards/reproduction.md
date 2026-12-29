# Reproduction — Reject malformed leaf lists and tuples in the P2MR test tree builders

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`
- `test/functional/test_framework/p2mr.py`

## Cited source locations

- `test/functional/test_framework/p2mr.py:55-62` (`p2mr_construct: no validation, delegates to taproot_tree_helper`) — FND-237629
- `test/functional/test_framework/script.py:863-880` (`taproot_tree_helper: empty and single-leaf lists accepted`) — FND-237629
- `src/script/interpreter.cpp:2270-2296` (`depth-zero control block: set_success without executing; ECC leaf dispatch; unknown versions succeed`) — FND-237629
- `test/functional/feature_p2mr.py:265-266` (`deliberate single-leaf tree built by shipped test code`) — FND-237629
- `test/functional/feature_p2mr.py:540-550` (`depth-zero spend: mempool -26 but valid in a block`) — FND-237629
- `test/functional/test_framework/p2mr.py:179-182` (`p2mr_tripwire_script: shipped ECC-only two-leaf tree`) — FND-237629
- `contrib/p2mr/gen_hybrid_secp256k1_vectors.py:68-72` (`the only in-code acknowledgement: a comment, not a check`) — FND-237629
- `doc/p2mr-pqc.md:59-59` (`always build trees of two leaves or more`) — FND-237629
- `doc/p2mr-pqc.md:165-165` (`every output is expected to have a PQC leaf as well`) — FND-237629
- `test/functional/test_framework/script.py:863-900` — FND-270822
- `test/functional/test_framework/p2mr.py:55-62` — FND-270822
- `doc/p2mr-pqc.md:62-69` — FND-270822
- `src/script/interpreter.cpp:2270-2296` — FND-270822

## Suggested fix for FND-237629

Reject empty and single-leaf lists in `p2mr_construct`, warn when no
leaf is version 0xc2, and mirror the two rules in the helper's
docstring.

## Suggested fix for FND-270822

In taproot_tree_helper or p2mr_construct, reject leaf tuples whose length is not three when a leaf version is required.
