# Floating-point math

The [C++ header](../lib/c++/include/cmath) and [compatibility header](../lib/runtime/include/math.h)
share binary32 and binary64 implementations. Integer arguments participate
in the additional math overloads with the rank of double. The existing
target model computes long double expressions in binary64, including
where object storage occupies 16 bytes.

The [type-generic math header](../lib/runtime/include/tgmath.h) includes
`<cmath>` and `<complex>`. Real and complex arguments select overloads
in `std` as specified by
[tgmath.h.syn](https://timsong-cpp.github.io/cppwp/n5050/tgmath.h.syn).

## Square root in CFIR

The unary instruction `{"op":"sqrt","type":"f64","id":2,"args":[1]}`
takes one floating-point value and produces a value of the same type.
The verifier rejects width changes, integer operands and wrong argument
counts. Both the constant evaluator and the VM use the typed arithmetic
evaluator. Constant propagation can replace the instruction with a literal.
Variable operands lower directly to the following instructions.

| Target architecture | binary32 | binary64 |
| --- | --- | --- |
| x86-64 | SQRTSS | SQRTSD |
| AArch64 | FSQRT S | FSQRT D |
| RV64 | FSQRT.S | FSQRT.D |

At runtime the root follows the active rounding mode. The library
checks negative arguments before computing the root. The C++26 overloads
permit constant evaluation. A negative finite argument is a domain error.
The two- and three-argument norms divide by the largest magnitude before
squaring to avoid intermediate overflow.

## Representation and rounding

[Binary decomposition](../lib/c++/include/__cf/binary_float) extracts
the integer significand and exponent without division. Subnormal inputs
are normalized before scaling. A result below the minimum normal value
is rounded once. In the default mode, halfway cases go to the even significand.
Classification, sign transfer and stepping to an adjacent value work on
the representation, including the two encodings of zero.

[The remainder calculation](../lib/c++/include/__cf/math_remainder)
performs binary long division without forming a floating-point quotient.
It tracks low quotient bits for `remquo` and uses quotient parity to
resolve ties in `remainder`. The residual has the sign of the dividend
for `fmod`. An exact zero retains that sign for all three interfaces.

## Fused multiply-add and integral rounding

The [fused operation](../lib/c++/include/__cf/math_fma) multiplies
integer significands exactly. A two-word accumulator aligns the addend
and retains the low product bits when the leading terms cancel. For
widely separated exponents the bottom bit records whether any discarded
bit was nonzero. The final conversion rounds once to the destination
precision, including for subnormal results. Intermediate products can
exceed the largest finite value and still yield a finite sum.
[Boundary cases](../tests/conformance/cases/library/cmath-fma.cpp) cover
cancellation, half-way ties and both signs of zero.

The default environment rounds to nearest with ties to even for
`nearbyint`, `rint` and their integer counterparts. The `round` family
rounds ties away from zero. Integer conversions check the rounded value
against the destination range before converting. Out-of-range inputs
report a domain error and return the lowest integer of that type.

## Floating-point environment

[`<cfenv>`](../lib/c++/include/cfenv) and [`<fenv.h>`](../lib/runtime/include/fenv.h)
provide the [environment functions](https://timsong-cpp.github.io/cppwp/n5050/cfenv.syn).
Each thread inherits its creator's flags and control state, then modifies
its own environment independently. See [thread inheritance](https://timsong-cpp.github.io/cppwp/n5050/cfenv.thread).

CFIR `fenv_get` takes no operands and returns a `u64` image. `fenv_set`
takes one such image and returns void. The register layout depends on
the target. Only images produced by the same target are meaningful.

| Target | Environment | Rounding field |
| --- | --- | --- |
| x86-64 and VM | MXCSR in the low word | Bits 13 and 14 |
| AArch64 | FPCR above FPSR | Bits 54 and 55 |
| RV64 | FCSR in the low word | Bits 5 through 7 |

The [VM](../src/ir/vm_float.cpp) translates the requested rounding
direction, runs one operation in an isolated host environment and
accumulates the raised flags in the guest thread. Checked VM rules for
division by zero and out-of-range casts still apply. Constant evaluation
uses the default rounding direction and rejects access to the dynamic
environment.

The optimizer preserves operations with observable flags even if the
result is discarded. It folds constants when downward and upward
evaluation give identical bits and neither evaluation raises exceptions.
This includes the sign of zero. The policy applies throughout the
translation unit. The compiler does not switch it off in response to
`#pragma STDC FENV_ACCESS OFF`.

`FLT_ROUNDS` reads the dynamic mode at runtime. `nearbyint` preserves
the inexact flag, while `rint` sets it when a finite input requires
rounding. Binary scaling and fused multiply-add select the directed
endpoint for inexact results, including subnormal values and overflow.
Exception masks remain in non-stop mode through the standard interface.
Explicit raises accumulate status flags. The x87 environment and the
behavior of externally enabled traps are outside the current model.

The [rounding probe](../tests/fenv-oracle.cpp) compares result bits and
exception flags with the host library in all four directions. The
[effects test](../tests/programs/fenv_effects.cpp) also observes discarded
and repeated operations. Unicorn's x86 SSE emulation can omit implicit
updates to MXCSR status flags. Use the native Linux and VM tests for
those observations.

## Verification and limits

~~~sh
python3 tests/run.py build/bin IR.test_sqrt_ir IR.test_fenv_ir Source.test_fenv_effects
make fenv-diff
make conformance TEST_FLAGS='--strict --filter "/cmath-"'
make math-diff MATH_FLAGS='--count 4096'
~~~

The [differential driver](../tests/math_diff.py) feeds the same finite
operands to the native target and a reference C++ implementation. It
compares 20 fields at each optimization level, including both signs of
zero, normalized and subnormal boundaries, the low three quotient bits,
split exponents, the fused sum and the residual left after subtracting
the rounded product. The clause tests cover exceptional inputs separately.

The current implementation has partial math coverage. Directed rounding and
exception flags for transcendental functions, NaN payload strings,
additional [extended formats](status.md#fixed-width-floating-point-types)
and the full set of error conditions remain open. The library uses the
target errno interface for the domain and range errors it reports.
The VM and freestanding targets use a thread-local integer supplied by
[`<cerrno>`](../lib/c++/include/cerrno).

## Exponentials and logarithms

[Range reduction](../lib/c++/include/__cf/math_exp) splits the natural
logarithm of two into a high part and a residual. For exponentials the
reduced argument has magnitude at most half the logarithm of two. The
series starts with the quadratic term so that `expm1` can keep the
leading argument separate. Logarithms normalize the significand close
to one, then use the odd series for the inverse hyperbolic tangent.
`log1p` compensates for the rounding of the sum near one.

The elementary part of `make math-diff` can be run directly with
`python3 tests/elementary_diff.py --count 4096`. It compares seven
binary64 functions at two optimization levels with a 90-digit decimal
model. The report gives the maximum distance between representable
values for each function. The default two-step tolerance is a regression
threshold. It does not imply correct rounding or an error bound over
all inputs.

## Trigonometric functions

The [circular functions](../lib/c++/include/__cf/math_trig) reduce
finite magnitudes to a quadrant and a remainder of magnitude at most π/4. Below 2^19, the first two pieces of π/2 have 33 significant
bits each. Multiplication by the quadrant count is exact for each of
those pieces. For larger angles a window of a 1,344-bit expansion of
2/π supplies two quadrant bits and 192 fractional bits. The reduction
complements the fraction before floating-point conversion when the
nearest multiple is above the input.

The sine and cosine polynomials use the low word of the reduced argument
to correct the leading result. Tangent takes their ratio. Inverse
functions use an arctangent series with an additional rotation for
arguments near the diagonal. The signs of both input zeros matter for
`atan2`.

Run `python3 tests/trig_diff.py --count 4096` for the [decimal comparison](../tests/trig_diff.py).
It computes π at 465 digits with the arithmetic-geometric mean iteration,
checks every table limb and reduces magnitudes up to the binary64 maximum.
The inverse function model uses repeated half-angle steps. The driver
checks the signs of zeros and reports the greatest observed distance
between binary64 results at both optimization levels.

## Powers, roots and hyperbolic functions

The [power implementation](../lib/c++/include/__cf/math_power) keeps a
second word through the logarithm, multiplication by the exponent and
subtraction of a multiple of log(2). This preserves accuracy when a base
close to one meets a large exponent. The signs of results at negative
bases depend on the parity of integer exponents. The cube root separates
the exponent into a multiple of three and a remainder, uses Newton
iteration on a bounded interval and corrects the result using a
two-word residual.

The [hyperbolic functions](../lib/c++/include/__cf/math_hyperbolic) use
`expm1` and `log1p` near zero. For large arguments, `sinh` and `cosh`
reduce the final binary exponent by one before scaling. This handles
the interval where the exponential overflows but its half is finite.
The inverse functions use a logarithmic expression at large magnitudes
to avoid squaring inputs near the largest finite value.

The [power comparison](../tests/power_diff.py) exercises all eight
functions. It covers powers of both neighbors of one, subnormal powers
of two, negative bases with integer exponents and boundary values for
the hyperbolic functions. Use `python3 tests/power_diff.py --count 4096`
or `make math-diff` to include the other numerical checks.

## Error and gamma functions

The [error function implementation](../lib/c++/include/__cf/math_gamma)
uses a [power series](https://dlmf.nist.gov/7.6#i) through magnitude
1.5. For larger arguments the [continued fraction](https://dlmf.nist.gov/7.9#E1)
evaluates the complementary tail directly. Near underflow the exponential
is scaled up by a power of two until after multiplication by the fraction.

For small arguments the gamma recurrence shifts the argument to the
interval from 1.5 to 2.5. A [series for log gamma](https://dlmf.nist.gov/5.7#E3)
centered at two gives the logarithm there. The implementation also uses
[Stirling's expansion](https://dlmf.nist.gov/5.11#E1) above the transition
at twelve and [reflection](https://dlmf.nist.gov/5.5#ii) below negative
twelve. Close to a negative integer it computes the logarithm of the
distance to the pole separately. This avoids rounding the large terms
before they cancel.

[The generator](../scripts/math_coefficients.py) builds pairs of binary64
coefficients from decimal and rational calculations. It independently
checks convergence with two Euler-Maclaurin cutoffs. Regenerate with
`python3 scripts/math_coefficients.py`.

Run `make gamma-diff CXX=g++ GAMMA_FLAGS='--count 4096'` to check the
generated file and compare both optimization levels against a host
[binary128 probe](../tests/gamma_diff.py). This optional test needs GCC
with the quadmath header and library. The target implementation has no
quadmath dependency.

## Editions

The target exposes `__cpp_lib_constexpr_cmath` through `<cstdlib>`,
`<cmath>` and `<version>` from C++23. C++26 adds the elementary functions
to constant evaluation. The current rounding environment functions
remain runtime operations.

The [C++26 synopsis](https://timsong-cpp.github.io/cppwp/n5050/cmath.syn)
includes `nextup` and `nextdown`. They step in a fixed direction even
from a signed zero. The [extrema tests](../tests/conformance/cases/library/cmath-extrema.cpp)
distinguish the NaN-propagating maximum and minimum from the `_num`
variants, which choose the numeric input if only one argument is NaN.
The extrema order negative zero below positive zero.

## Orthogonal polynomials

The [polynomial implementation](../lib/c++/include/__cf/math_polynomial)
uses three-term recurrences for Hermite, Laguerre and Legendre values.
The [classical polynomial](https://dlmf.nist.gov/18.9) and
[Legendre](https://dlmf.nist.gov/14.10) recurrences operate on a pair of
binary64 words. The implementation separates powers of two before a
product or a factorial ratio could overflow. For a subnormal result the
low word selects the side of a rounding midpoint.

[Associated Legendre](https://timsong-cpp.github.io/cppwp/n4950/sf.cmath.assoc.legendre)
uses the derivative without a phase factor. Its order can exceed its
degree, giving a zero derivative. The
[spherical function](https://eel.is/c++draft/sf.cmath.sph.legendre)
includes the phase and normalization and requires the order to be at
most the degree. It uses both reduced trigonometric components to retain
the sine near a pole. For these polynomial functions cfcpp returns a
quiet NaN and sets `errno` to `EDOM` when a degree or a Laguerre order
is 128 or greater. A NaN argument takes precedence and leaves `errno`
unchanged.

`make special-diff POLYNOMIAL_FLAGS='--count 4096'` evaluates the six
functions at both optimization levels. The [reference](../tests/polynomial_diff.py)
forms the polynomial coefficients directly with integer factorials
and evaluates the sums in decimal arithmetic. The checks include
subnormal inputs, endpoints and high degrees. The tolerance is one
binary64 step with either sign accepted for zero.

## Beta, the exponential integral and the Riemann zeta function

The [integral and gamma routines](../lib/c++/include/__cf/math_special_gamma)
use a finite product for small integral beta parameters and otherwise
combine logarithms. For widely separated parameters the implementation
expands the ratio of two gamma functions before taking the difference.
This retains the contribution of the smaller parameter even when the sum
of the two would round to the larger one.

The exponential integral combines its [power series](https://dlmf.nist.gov/6.6)
with a backward continued fraction for arguments below minus four and
an [asymptotic expansion](https://dlmf.nist.gov/6.12) above 46. Combining
the exponential with its scale before rounding extends the useful range
beyond that of the exponential alone.

The [zeta implementation](../lib/c++/include/__cf/math_zeta) completes a
finite sum with an [Euler-Maclaurin tail](https://dlmf.nist.gov/25.2).
For arguments below minus one half it uses
[reflection](https://dlmf.nist.gov/25.4) with the sine argument reduced
in units of half pi. Negative even integers give exact zeros. The pole
at one reports a domain error. The exponential integral at zero returns
negative infinity and reports a range error.

`make special-diff SPECIAL_FLAGS='--count 4096'` also runs a
[reference comparison](../tests/special_diff.py) on LP64 hosts with
[GNU MPFR](https://www.mpfr.org/mpfr-current/mpfr.html) available as
`libmpfr.so.6`. It evaluates at 192 bits and uses 1280-bit log-gamma
values for large beta arguments to avoid overflow of intermediate gamma
factors. This is an optional host test dependency.

## Elliptic integrals

The [six elliptic integrals](../lib/c++/include/__cf/math_elliptic) use
[Carlson symmetric forms](https://dlmf.nist.gov/19.25).
[Duplication](https://dlmf.nist.gov/19.26) reduces the spread of the
arguments. A degree-five expansion in deviations from their weighted
mean completes the integral. For the second kind, permuting the
arguments of the symmetric integral gives a sum of nonnegative terms.
A [change of characteristic](https://dlmf.nist.gov/19.7#iii) avoids
subtraction of nearly equal terms for a large negative characteristic
in the third kind.

Incomplete integrals account for full periods separately from the
last quadrant. With a characteristic above one, the real integral
is evaluated up to its first pole. An interval crossing that pole
reports a domain error. The [adjacent endpoints](../tests/conformance/cases/library/cmath-elliptic-pole.cpp)
exercise this decision when the sine alone would round away information
needed to determine the sign of the denominator.

`make special-diff ELLIPTIC_FLAGS='--count 1024'` includes a separate
[binary128 quadrature](../tests/elliptic-oracle.cpp) with GCC and
libquadmath. The reference integrates the defining functions with a
tanh-sinh substitution. It changes the variable in the third integral
for large negative characteristics. The [comparison](../tests/elliptic_diff.py)
includes moduli and characteristics one binary64 step below one.

## Cylindrical and spherical Bessel functions

The [Bessel functions](../lib/c++/include/__cf/math_bessel) use real
arguments at or above zero. The current implementation evaluates
cylindrical orders with magnitude below 128 and spherical orders below
128. Outside these ranges it returns a quiet NaN and reports a domain
error. This leaves larger negative cylindrical orders unimplemented.
The [special function header](../lib/c++/include/__cf/math_special)
provides the arithmetic overloads and suffixed functions. The feature
macro `__cpp_lib_math_special_functions` is visible through `<cmath>`
and `<version>`.

* The [regular series](../lib/c++/include/__cf/math_bessel_series)
  applies the leading power and reciprocal gamma after summation. At
  negative nonintegral orders it continues past potentially small
  denominators before testing convergence. For large arguments it uses
  [Hankel expansions](https://dlmf.nist.gov/10.17) for the starting
  orders, retaining the reduced phase separately from the order shift.
  The regular solution uses [backward recurrence](https://dlmf.nist.gov/10.74)
  above the turning point and normalizes against the larger starting
  value. The spherical recurrence retains a factor of the argument until
  the final division.
* The [second-kind series](../lib/c++/include/__cf/math_bessel_second)
  propagates the divided difference between opposite fractional orders.
  At integer order its initial value uses the limiting logarithm.
  For the modified function of the second kind, a scaled
  [integral representation](https://dlmf.nist.gov/10.32) at moderate
  arguments connects the power series and the
  [large-argument expansion](https://dlmf.nist.gov/10.40). The modified
  first kind uses a continued fraction and the Wronskian at large
  arguments.
* The [range case](../tests/conformance/cases/library/cmath-bessel-range.cpp)
  exercises rescaling in a high-order recurrence. The
  [negative-order case](../tests/conformance/cases/library/cmath-bessel-negative.cpp)
  checks a second peak in the power series near a negative integer.

`make special-diff BESSEL_FLAGS='--count 1024'` includes a
[Bessel comparison](../tests/bessel_diff.py) using MPFR 4.2 or later.
It uses MPFR directly for integer cylinder functions of the first and
second kind. Decimal series, harmonic sums and half-order factorials
supply the remaining references. The precision grows with the argument
to handle cancellation between modified functions of opposite orders.
For oscillatory solutions past the turning point the test measures
spacing at the amplitude when the value is near a zero. It reports
the worst observed error separately for each family.
