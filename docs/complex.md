# Complex numbers

The [complex header](../lib/c++/include/complex) stores the real and
imaginary components in a two-element array. The [layout test](../tests/conformance/cases/library/complex-layout.cpp)
checks that writes through both views described in
[complex.numbers](https://timsong-cpp.github.io/cppwp/n5050/complex.numbers)
are visible through the member functions. Copying a value is trivial.
Widening conversions are implicit. The three component types use the
target's existing floating-point formats, including binary64 evaluation
of long double.

## Arithmetic and principal values

* The [arithmetic implementation](../lib/c++/include/__cf/complex_arithmetic)
  splits each finite product into a two-word significand and an exponent.
  Products are aligned before addition, and division combines numerator
  and denominator exponents after computing their ratio. This keeps
  cross products of very large and very small components representable.
* The [elementary functions](../lib/c++/include/__cf/complex_functions)
  use the sign of an imaginary zero to select the side of a cut. The
  square root scales by the larger magnitude and obtains the smaller
  component from the product of both components. Near the unit circle
  the logarithm uses the residual of the squared magnitude relative to
  one. Inverse circular functions use distances from the two branch
  points. See the [cut tests](../tests/conformance/cases/library/complex-branch.cpp).
* The [power overloads](../lib/c++/include/__cf/complex_math) promote mixed
  operands, use repeated squaring for small integer exponents and
  otherwise evaluate the exponential of the product with the principal
  logarithm. The implementation defines the complex power of zero with
  exponent zero as one.
* [Stream extraction](../lib/c++/include/__cf/complex_io) accepts a bare
  real value, a parenthesized real value or a pair. The destination
  changes only after the last required character has been read. Insertion
  formats the complete pair before applying field width.

The C++26 mode adds [tuple access](https://timsong-cpp.github.io/cppwp/n5050/complex.tuple)
and constant evaluation of principal values. The
[tuple case](../tests/conformance/cases/library/complex-tuple.cpp)
combines structured bindings, mutable references and `std::apply`.

## Verification

`make complex-diff CXX=g++ COMPLEX_FLAGS='--count 8192'` runs a host
binary128 [reference probe](../tests/complex-oracle.cpp) and compares
the two components of 17 operations at both optimization levels. The
reference needs GCC and libquadmath. Target programs use cfcpp headers
and the target math implementation. The [driver](../tests/complex_diff.py)
checks signed zero, overflow, subnormal operands, the unit circle, points
next to branch cuts and seeded finite inputs. It permits a one-step
difference for products and quotients and six steps for elementary
functions in the ordered binary64 representation.

These sampled limits are regression thresholds. Rounding for arbitrary
powers, all combinations of nonfinite operands, floating-point status
flags and alternate rounding modes remain incompletely tested.
