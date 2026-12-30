# Changes and sources — Skip --mine-cmd in the P2MR demo when a block has already arrived

next_block() reads the height and runs the mine command without checking whether a block arrived, so it can mine an extra block and then return at once. Record the height before each step's broadcasts and mine only if the height is unchanged.

| File | Reason | Findings |
| --- | --- | --- |
| `contrib/p2mr/demo.py` | next_block() now receives the height from before the step's broadcasts and runs --mine-cmd only if no block has arrived since, then waits for the height to move past that value. | [FND-333369](https://shrincs.review/findings/FND-333369/) |