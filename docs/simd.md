# Data-parallel types

The C++26 [`<simd>` header](../lib/c++/include/simd) follows the
[N5050 synopsis](https://timsong-cpp.github.io/cppwp/n5050/simd.syn).
The types are in `std::simd`. The header also makes the algorithm, bit,
real and complex math overloads specified by the synopsis available in
`std`. It defines `__cpp_lib_simd` as `202603L`,
`__cpp_lib_simd_complex` as `202502L`, and
`__cpp_lib_simd_permutations` as `202506L`.

```cpp
#include <simd>

int main() {
  namespace s = std::simd;
  using V = s::vec<int, 4>;
  int input[] = {19, -2, 23};
  V x = s::partial_load<V>(input);
  return s::reduce(x, x > 0) == 42 ? 0 : 1;
}
```

## Representation and conversions

* The [ABI tag](../lib/c++/include/__cf/simd_traits) records a width
  from 1 through 64. The default is `16 / sizeof(T)` for an enabled
  element type. A vector stores an array of elements in index order.
  A mask stores one unsigned 64-bit word. Bit zero selects element zero.
  The same representation is used across translation units at both
  optimization levels. Generated code uses scalar CFIR operations.
  There is no guarantee of packed instructions or a speedup.
* The element types are the standard signed and unsigned integer types,
  the character types, `float`, `double`, `float32_t`, `float64_t`, and
  complex specializations of those floating types. A mask for a 16-byte
  element has no corresponding signed integer lane for unary arithmetic.
* A scalar broadcast accepts a value-preserving arithmetic conversion or
  a [representable constant](../tests/conformance/cases/library/simd-constants.cpp).
  Generator constructors check the return type at each index and invoke
  the generator once per index in ascending order. The random access
  iterators read values and use `default_sentinel` as the end.

## Memory and lane selection

`alignment_v<V, U>` is `alignof(U)`. The aligned and over-aligned flags
are promises about the base address. The VM checks the alignment at
runtime. Constant evaluation does not inspect numeric addresses.
`flag_convert` permits an explicit element conversion for a memory
transfer that would otherwise lose values.

An [unchecked load or store](../lib/c++/include/__cf/simd_load)
requires space for the full width. Partial transfers access only the
selected elements within the range. Partial loads supply zero for other
lanes. Indexed gathers and scatters allow non-consecutive addresses.
Selected scatter indices must be distinct, including for partial
transfers. The [scatter check](../lib/c++/include/__cf/simd_gather)
uses a 64-bit filter and compares the original indices on a collision.

[Static permutations](../lib/c++/include/__cf/simd_permute) accept a
constant index mapping and can change the width. Both `zero_element`
and `uninit_element` produce value-initialized elements in this
implementation. Dynamic permutations use an integral index vector.
`compress` preserves the order of the selected values. `expand` fills the
unselected positions from the original vector, defaulting to zero.

## Reductions and mathematics

The [reduction implementation](../lib/c++/include/__cf/simd_reduce)
combines selected values in index order using one-element vectors.
An empty selection returns the prescribed identity. A one-element
selection returns that value directly, including its zero sign.
The scalar [math](math.md) and [complex](complex.md) implementations
determine lane precision and exceptional results. Output vectors for
`frexp`, `modf` and `remquo` are written after reading the inputs.

The N5050 [synopsis](https://github.com/cplusplus/draft/blob/n5050/source/numerics.tex#L15877)
places the argument of `llrint` in a non-deduced context. This header uses
the [detailed declaration](https://github.com/cplusplus/draft/blob/n5050/source/numerics.tex#L18510),
which deduces `V` from `const V&` and rebinds the result to `long long`.

## Verification

[Lane selection tests](../tests/programs/simd_lanes.cpp) cover every
eight-lane mask across nine tail lengths, with four sets of generated
inputs per combination. The [math test](../tests/programs/simd_math.cpp)
compares 116 calls with scalar evaluations, including bitwise comparisons
of floating components. Both programs run at `-O0` and `-O2` in
`make regression`. To run the individual standard cases, use

```sh
python3 tests/conformance/run.py --bin build/bin --strict --filter '/simd-'
```
