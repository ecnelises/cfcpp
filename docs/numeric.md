# Numerical algorithms and integer boundaries

[`<numeric>`](../lib/c++/include/numeric) order overloads for accumulate, inner product, reduce and transform reduce, partial sum, adjacent difference, inclusive and exclusive scan, transform scan, `iota`, greatest common divisor, least common multiple, and midpoint. C++23 adds `ranges::iota`, and C++26 enables `saturating_add`, `saturating_sub`, `saturating_mul`, `saturating_div`, and `saturating_cast` per [N5050](https://timsong-cpp.github.io/cppwp/n5050/numeric.sat). Execution policy overloads are not yet implemented.

## Semantic Selection

- `accumulate`, `partial_sum`, and `inner_product` treat the accumulator as an rvalue in the operation. `adjacent_difference` saves the current value before writing back, supporting overlapping input and output. `reduce` and scan use a left-associative evaluation order. If the reduction accumulator is not assignable, it is reconstructed in separate storage.
- Exclusionary scanning supports single-pass stream input by saving the current value before incrementing the input iterator, while forward iterators detect the end via a copy; both paths avoid computing the last item that does not appear in the output, and the behavior of custom single-pass proxies still requires expanded testing.
- `gcd` and `lcm` independently take the magnitudes of the two numbers before checking representability in a common type. `midpoint` halves the unsigned distance for integers, rounding odd differences toward the first argument. Floating-point implementations choose between adding then dividing or halving then adding based on magnitude to avoid intermediate sum overflow. The precision of the current `long double` remains limited by the target implementation.
- [Integer arithmetic helper code](../lib/c++/include/__cf/integer_arithmetic)uses sign, magnitude low word, and carry. It covers standard signed and unsigned integer types up to 64 bits in existing targets. Saturating operations return the nearest endpoint. [`<stdckdint.h>`](../lib/runtime/include/stdckdint.h) Global function templates are provided with a [N5050 compatible interface](https://timsong-cpp.github.io/cppwp/n5050/numerics.c), writing back values reduced to the target width even when out of range, while returning `true`.
- The VM reports unrepresentable greatest common divisor operands, least common multiple results, and saturated division by zero as precondition violations. Midpoint of cross-object pointers is caught by pointer difference checks. When static requirements fail, the primary diagnostic points to the call site, while the note retains the location in the C++ header or compatibility header.

## Bit counts in CFIR

[Bit counting](../lib/c++/include/bit) uses the unary instructions
`clz`, `ctz` and `popcount`. Each takes one unsigned operand and returns
a value of the same width. CFIR accepts `u8`, `u16`, `u32` and `u64`.
For zero, the first two operations return the operand width and the third
returns zero. The header converts the result to `int`. Constant evaluation,
the optimizer and the VM share the [typed evaluator](../src/ir/eval.cpp).

| Architecture | Leading and trailing zeros | Population count |
|---|---|---|
| x86-64 | BSR and BSF with conditional moves for zero | Parallel sums over bit fields and bytes |
| AArch64 | CLZ with RBIT for trailing zeros and adjustment for narrow types | CNT and ADDV on eight bytes |
| RV64IMAFD | Binary search over the operand width | Parallel sums over bit fields and bytes |

The encoders work on the baseline instruction sets, including x86-64
processors without POPCNT and RISC-V processors without Zbb.
[The native model](../tests/programs/bit_counts.cpp) compares the results
with individual bit tests for every 8-bit and 16-bit input and 65,536
samples each at 32 and 64 bits. The cross-target cases cover every
single-bit position, its complement and zero.

The [C++26 bit utility header](../lib/runtime/include/stdbit.h) exposes
the [C23 bit operations](https://timsong-cpp.github.io/cppwp/n5050/stdbit.h.syn).
Each suffixed function converts its argument to the named unsigned
type. The generic templates require unsigned integer types. The four
`stdc_first_*` functions return one-based positions, with zero for
an absent bit. The result type of a count is `unsigned int`. The three
native instruction sets use little-endian byte order. The VM rejects
an unrepresentable bit ceiling at the call site.

## Re-test

~~~sh
python3 tests/run.py build/bin IR.test_bit_count_ir Source.test_bit_counts
make arithmetic ARITHMETIC_FLAGS="--seed 5050 --count 16384"
python3 tests/run.py build/bin Source.test_saturation Source.test_library_mandate_notes
make conformance TEST_FLAGS='--filter "/numeric-|/accumulate|/gcd-lcm|/stdbit-|/bit-" --strict'
~~~

[Byte Model](../tests/programs/saturation.cpp) Iterates over 65,536 input pairs for both signed and unsigned bytes. It uses `int` to compute expected values and explicitly takes the modulo 256, checking saturation arithmetic, integer midpoints, and mixed-sign check operations. Division by zero is separately verified using VM and compile-time counterexamples.

[Wide Integer Model](../tests/integer_arithmetic.py) independently computes each of the 40 input fields using arbitrary-precision integers in Python. The fixed set covers 4,624 pairs of boundary values, while the random set includes multiplications near carry limits and additions of opposite signs near cancellation. `-O0` and `-O2` both require exact output line and field counts. `build/arithmetic.json` records the seed, input volume, difference count, and the first eight differences. This model validates the native execution path, alongside seven target mini-programs organized by draft clauses.

## Differences from the reference implementation

- [The header summary in N4950](https://timsong-cpp.github.io/cppwp/n4950/numeric.ops.overview) declares `ranges::iota` in `<numeric>`. GCC 14 with libstdc++ cannot find this name in the test [that does not include the algorithm header](../tests/conformance/cases/library/numeric-ranges-iota.cpp). In other tests, `<algorithm>` is explicitly included to allow this combination to continue verifying sentinel, move, and borrow behaviors.
- [The reduce in N4950](https://timsong-cpp.github.io/cppwp/n4950/reduce) requires the initial value type to satisfy `Cpp17MoveConstructible`. In the case where [lacks an assignment operator](../tests/conformance/cases/library/numeric-reduce-construction.cpp), all four binary invocations can be converted to the target type. Both GCC 14 with libstdc++ and Clang 19 with libc++ attempt to use the deleted assignment operator. Retain the contrast of differences.
- In GNU compatibility mode, EDG 7.0 combined with the aforementioned libstdc++ also locates the assertion errors for `gcd(bool, int)` and `lcm(int, double)` within the library headers. The tester requires the primary error from the reference implementation to match the call line, and instantiation hints do not count as a pass on their own. See [EDG compared to](edg.md).
