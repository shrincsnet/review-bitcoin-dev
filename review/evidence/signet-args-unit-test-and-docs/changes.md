# Changes and sources — Test signet seed/blocktime storage and document -signetchallenge requirement

No unit test verifies seed node preservation or block-time spacing storage, and the option help and guide omit that -signetblocktime fails without an explicit -signetchallenge. This PR extends the custom-signet unit test and clarifies the option description and guide.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/validation_tests.cpp` | New tests check that -signetseednode values and -signetblocktime reach the signet params, that the default spacing is kept otherwise, and that -signetblocktime without -signetchallenge throws. | [FND-360981](https://shrincs.review/findings/FND-360981/) |
| `src/chainparamsbase.cpp` | The -signetblocktime help now says an explicit -signetchallenge is required and startup fails without one. | [FND-361110](https://shrincs.review/findings/FND-361110/) |
| `doc/p2mr-pqc.md` | The signet guide example notes that signetblocktime needs signetchallenge to be set explicitly. | [FND-361110](https://shrincs.review/findings/FND-361110/) |