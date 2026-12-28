# Changes and sources — Harden buried-deployment handling with an assert and a name-uniqueness test

ApplyDeploymentOptions silently ignores an out-of-range deployment key, while DeploymentName and the status helpers assert. Nothing checks that deployment names are distinct or that the name lookup maps back to the same deployment. Add the missing assert and a unit test over all valid buried deployments.

| File | Reason | Findings |
| --- | --- | --- |
| `src/kernel/chainparams.cpp` | Assert ValidDeployment on each activation height key so an out-of-range deployment aborts instead of being silently ignored. | [FND-275659](https://shrincs.review/findings/FND-275659/) |
| `src/test/p2mr_tests.cpp` | Add a separately named test suite checking that buried-deployment names are pairwise distinct and that lookups map back to the same deployment, avoiding a duplicate test registration. | [FND-275296](https://shrincs.review/findings/FND-275296/) |