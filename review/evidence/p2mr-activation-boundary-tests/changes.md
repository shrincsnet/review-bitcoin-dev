# Changes and sources — Test P2MR activation boundaries at height N-1 and N

feature_p2mr.py mines its only accepted garbage witness v2 spend at height 112, empty blocks at 119 and 120, and tests rejections only from height 122. It also never offers a valid 0xc2 spend at tip ACTIVATION_HEIGHT - 1. This PR pins both boundaries.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Add a height-based test that replays every rule-violating script vector at P2MRHeight - 1 (accepted), P2MRHeight and P2MRHeight + 1 (rejected with the vector's script error). | [FND-268699](https://shrincs.review/findings/FND-268699/) |