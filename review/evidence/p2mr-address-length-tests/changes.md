# Changes and sources — Add witness v2 program-length boundary tests for P2MR addresses

Today only a 20-byte non-32-byte case exists, so a lower bound of 32 bytes would label 33/40-byte v2 programs as P2MR without any test failing. Add the boundary lengths and a signet address round-trip vector.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Cover witness v2 programs of 2, 20, 31, 33 and 40 bytes (unknown programs with destination round trips) and 32-byte P2MR addresses on all networks, so a relaxed length check fails. | [FND-336741](https://shrincs.review/findings/FND-336741/) |