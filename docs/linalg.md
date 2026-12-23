# Linear algebra

The C++26 [linear algebra header](../lib/c++/include/linalg) operates on
[mdspan views](mdspan.md). It follows the [N5050
synopsis](https://timsong-cpp.github.io/cppwp/n5050/linalg.syn) and exposes
`__cpp_lib_linalg` as `202511L`. The implementation uses scalar loops in
the project headers and has no external BLAS dependency.

```cpp
#include <linalg>

int main() {
  using namespace std::linalg;
  double data[]{2, 0, 1, 3};
  double rhs[]{4, 8};
  std::mdspan a(data, 2, 2);
  std::mdspan b(rhs);
  triangular_matrix_vector_solve(a, lower_triangle, explicit_diagonal, b);
  return b[0] == 2 && b[1] == 2 ? 0 : 1;
}
```

## Views and shapes

A scaled or conjugated view transforms a value when it is read. Its offset
policy carries the transformation through slicing. Two conjugations
cancel. [Transposition](../lib/c++/include/__cf/linalg_transpose) exchanges
the extents and layout order, swaps explicit strides, or wraps a custom
mapping. For packed storage it exchanges both the triangle and the
storage order. A statically padded mapping retains its padding multiple.
Recomputing the pitch avoids passing a stride larger than the compile-time
multiple as a constructor argument.

[Packed storage](../lib/c++/include/__cf/linalg_packed) maps both halves
of an order-`n` square to the same `n * (n + 1) / 2` elements. This is
useful for triangle updates. An ordinary output matrix requires an
always-unique mapping. Static extent mismatches and conflicting packed
triangle tags fail during instantiation. Dynamic shape checks run before
the first read, including products with an empty contracted dimension.
The [VM](vm.md) reports precondition failures at the algorithm call.
The caller must satisfy the aliasing requirements. General overlap
detection for arbitrary accessors is outside these checks.

## Computation

| Family | Implementation |
|---|---|
| [Vector operations](../lib/c++/include/__cf/linalg_vector) | Accessors apply scaling and conjugation. Dot products can widen operands to the accumulator precision. |
| [Norms](../lib/c++/include/__cf/linalg_norm) | A two-word sum of squares uses a shared binary exponent. A change of scale rescales both words. The final root restores the exponent. |
| [Matrix products](../lib/c++/include/__cf/linalg_product) | The same loops process vectors and multiple rows or columns. Updates read the matching addend before writing the result, including when the addend is a scaled output view. |
| [Triangular systems](../lib/c++/include/__cf/linalg_triangular) | An in-place product traverses the rows or columns in reverse substitution order. Unit diagonals require no access or division. Left solves respect the order of multiplication for noncommutative values. |
| [Rank updates](../lib/c++/include/__cf/linalg_rank) | Each column contributes one outer product or a pair of cross products. Symmetric and Hermitian updates write only the specified triangle. |

All standard execution policies currently run sequentially. The policy
overloads terminate on exceptions from element operations. Ordinary calls
allow the exception to propagate. A policy does not select a vendor
library, a separate thread pool or a target-specific vector kernel.

## Draft questions

* The [N5050 index of maximum absolute
  value](https://timsong-cpp.github.io/cppwp/n5050/linalg.algs.blas1.iamax)
  names an extents type for the index. The header follows the
  [corrected return type](https://eel.is/c++draft/linalg.algs.blas1.iamax),
  using the view's `size_type` and its maximum value for an empty vector.
* The [Givens rotation equations](https://timsong-cpp.github.io/cppwp/n5050/linalg.algs.blas1.givens.lartg)
  require a real cosine. For `a = i` and `b = 0`, annihilating the second
  component forces `s = 0` and `c = ±1`. Neither choice gives a positive
  real first component. For complex inputs the
  [rotation](../lib/c++/include/__cf/linalg_rotation) follows the
  [LAPACK phase convention](https://raw.githubusercontent.com/Reference-LAPACK/lapack/master/SRC/zlartg.f90).
  The magnitude of `r` equals the norm and its phase follows a nonzero
  `a`. For real inputs `r` is nonnegative.

## Checks

The [native model](../tests/programs/linalg_products.cpp) checks both
directions of multiplication against independent loops on dense arrays.
It tests substitution with the resulting right-hand sides and checks
Gram matrices after a triangular update. The clause cases include custom
accessors, complex values, noncommuting quaternion factors, throwing
operations and invalid shapes.

```sh
python3 tests/run.py build/bin -k linalg
python3 tests/conformance/run.py --bin build/bin --strict --filter /linalg-
```

The tests do not establish a stability bound for every floating input.
Mixed arithmetic with user-defined value types, unusual proxy references
and nonfinite rotation inputs still need wider coverage. The target
precision limits described in [floating-point math](math.md) apply here.
