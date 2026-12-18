# Recorded evidence — Zero-initialize Jacobian/Fe limbs so infinity copies are well-defined

Question: Should the P-521 Jacobian and field-element types be zero-initialized so that Double(acc) on the infinity accumulator no longer copies indeterminate limbs, which is undefined behavior in C++20?

## FND-090746 — VerifySchnorr Double(acc) copies 27 uninitialized limbs (C++20 UB)

- Severity: **informational** · Reviews: 3
- Full record: [FND-090746](https://shrincs.review/findings/FND-090746/)

GRV-054039 concludes VerifySchnorr's initial Jacobian accumulator coordinates are unwritten and never read, claiming nothing fails. In pinned C++20 p521.cpp, Double(acc) returns a by value on i=520, memberwise-copying 27 indeterminate uint64_t limbs (C++20 UB, as documented in FND-042970).

### What is happening

The record's "unwritten and never read" clearance is false in C++20. In `src/crypto/p521.cpp`, `struct Fe` (lines 130–132) has no member initializer, and `struct Jacobian` (lines 360–365) initializes only `infinity{true}`, leaving all `27` `uint64_t` coordinate limbs indeterminate on `Jacobian acc;` (line 475). On iteration `i = 520` (lines 476–477), `VerifySchnorr` immediately calls `acc = Double(acc);`, and `Double` executes `if (a.infinity) return a;` by value (line 372). Under C++20 (`CMakeLists.txt` lines 84–86), returning and copy-assigning `Jacobian` performs memberwise reads of all `27` indeterminate `uint64_t` limbs, which is undefined behavior (`[basic.indet]/2` exempts only `unsigned char` and `std::byte`).

### Why it matters

Saying "nothing fails" hides a reachable C++20 undefined-behavior path executed on every `VerifySchnorr` call that passes range checks (already tracked in an earlier finding). The algebraic infinity-flag analysis itself remains valid.

## FND-090675 — Default Jacobian infinity copies trigger C++20 UB on every VerifySchnorr loop entry

- Severity: **informational** · Reviews: 3
- Full record: [FND-090675](https://shrincs.review/findings/FND-090675/)

GRV-053664 concludes 'No defect found' and 'no coordinate is read as a value' when Double returns default-initialized Jacobian acc at p521.cpp:372,475-477. Under required C++20 (CMakeLists.txt:84-86), copying 27 indeterminate uint64_t limbs is formal UB (already valid in FND-042970).

### What is happening

This finding is about a false no-defect dismissal in a merged P-521 verifier record, not the SHRINCS signature scheme. The pinned build already mandates C++20 (`CMakeLists.txt` lines 84-86). In `src/crypto/p521.cpp`, `struct Fe` (lines 130-132) holds nine uninitialized `uint64_t` limbs, `struct Jacobian` (lines 360-365) initializes only `infinity{true}`, and `VerifySchnorr` (lines 475-477) declares `Jacobian acc;` then unconditionally runs `acc = Double(acc);` at iteration 520. Returning `a` by value at line 372 performs memberwise copy construction and copy assignment of all 27 indeterminate `uint64_t` limbs, which is undefined behavior under ISO C++20 `[basic.indet]/2` on every call reaching the scalar loop.

### Why it matters

The record contradicts an earlier accepted finding on the exact same code path, misstates C++20's value-copy rule, and spawns redundant follow-up questions about already-settled undefined behavior. Because the underlying code defect is already recorded separately, this catalog discrepancy has informational severity.

## FND-091042 — Default Jacobian infinity copy in Double is C++20 UB, not harmless

- Severity: **informational** · Reviews: 3
- Full record: [FND-091042](https://shrincs.review/findings/FND-091042/)

A prior P-521 infinity-doubling note declares default-initialized Jacobian limbs harmless because nothing reads them while infinity is set. Under C++20 (CMakeLists.txt:84-85), Double(acc) returns a by value and assigns to acc (p521.cpp:369-372,475-477), copying 27 indeterminate uint64_t limbs (UB).

### What is happening

This finding concerns the SHRINCSNET node C++ implementation and a prior note about it, not the SHRINCS scheme itself. The claim that nothing reads the indeterminate limbs is false under C++20 (`CMakeLists.txt`, lines 84-85). `Fe` (`src/crypto/p521.cpp`, lines 130-132) leaves its nine `uint64_t` limbs uninitialized, and `Jacobian` (lines 360-365) initializes only `infinity{true}`, leaving 27 `uint64_t` limbs indeterminate. On loop iteration `i = 520` of every `VerifySchnorr` call passing key and range checks, line 477 runs `acc = Double(acc);`. Inside `Double` (line 372), `if (a.infinity) return a;` returns parameter `a` by value (non-elidable copy construction) and line 477 copy-assigns the result back to `acc`. Both copies read all 27 indeterminate `uint64_t` limbs, which is formal C++20 undefined behavior—an implementation defect already accepted in an earlier finding.

### Why it matters

The algebraic infinity-guard check and Python `None`-sentinel behavior remain valid, but classifying unconditional C++20 undefined behavior in consensus verification as harmless contradicts the C++20 standard and buries an accepted implementation finding.
