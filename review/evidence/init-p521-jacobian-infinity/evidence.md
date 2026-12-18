# Recorded evidence — Initialize P-521 Jacobian coordinates to avoid copying indeterminate limbs

Question: Should the P-521 Jacobian point type value-initialize its coordinates, or should Double() skip infinity, so VerifySchnorr never copies uninitialized limbs?

## FND-091371 — No-UB claim on P-521 Jacobian infinity overlooks indeterminate copy

- Severity: **informational** · Reviews: 3
- Full record: [FND-091371](https://shrincs.review/findings/FND-091371/)

GRV-052116 concludes no UB or uninitialized state occurs in p521.cpp's VerifySchnorr Jacobian loop. In fact Jacobian acc leaves 27 uint64_t limbs indeterminate, and Double(acc) on i=520 unconditionally copies them by value (C++20 UB, matching FND-042970).

### What is happening

This finding is about an archived analysis of src/crypto/p521.cpp rather than the SHRINCS scheme itself. While the group-law algebra for infinity, doubling, and inverses is correct, the code path explicitly triggers C++20 undefined behavior. In src/crypto/p521.cpp, lines 130-132, struct Fe declares uint64_t v[9] without an initializer, and struct Jacobian at lines 360-365 initializes only infinity{true}. Declaring Jacobian acc at line 475 leaves 27 uint64_t limbs indeterminate. On the first loop iteration (i = 520), line 477 executes acc = Double(acc), and line 372 returns a by value from a const reference, memberwise-copying 27 indeterminate uint64_t limbs (undefined behavior under C++20 [basic.indet]/2; C++20 is mandated in CMakeLists.txt, lines 84-86).

### Why it matters

The undefined behavior executes unconditionally on every VerifySchnorr call that reaches the verification loop — even on a 66-byte zero public key (since CURVE_B is a square modulo 2^521 - 1) and zero signature — refuting the record's blanket no-UB claim.
