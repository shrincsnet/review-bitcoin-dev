# Changes and sources — Document demo --mine-cmd, Tripwire three-leaf path and SHRINCS state reuse

The guide's demo section omits --mine-cmd and the fact that a tripped Tripwire drops the two ECC leaves. It also never warns that rerunning the demo restarts counters at zero, and the signer's CAUTION links to an anchor that does not resolve. Update the guide, the demo warning and the signer reference.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Documents --mine-cmd, the three-leaf path once the Tripwire has tripped, and the SHRINCS counter-reuse warning, and says what the signer's 'On Managing State' reference means with a link to the specification. | [FND-339611](https://shrincs.review/findings/FND-339611/) · [FND-340781](https://shrincs.review/findings/FND-340781/) |
| `contrib/p2mr/demo.py` | Adds the state-reuse warning to the demo's module docstring so it shows in --help. | [FND-340781](https://shrincs.review/findings/FND-340781/) |