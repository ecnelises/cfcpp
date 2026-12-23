# Time utilities

The [target header](../lib/c++/include/chrono) exposes durations, time
points and the duration literal operators in all three modes. C++26 also
enables the corresponding `hash` specializations when hashing the underlying
representation is possible. The header defines `__cpp_lib_chrono_udls`.
The broader `__cpp_lib_chrono` value remains pending.

## Representations and rounding

The predefined duration aliases use signed 64-bit counts. The periods for
years and months use the mean Gregorian year over 400 years and one twelfth
of that year. The conversion constructor [reduces its scale](../lib/c++/include/__cf/chrono_traits)
before checking representability. Common periods use the greatest common
divisor of the numerators and the least common multiple of the denominators.

[`duration_cast`](../lib/c++/include/__cf/chrono_duration) follows
[time.duration.cast](https://timsong-cpp.github.io/cppwp/n5050/time.duration.cast)
and performs any required multiplication and division in the common
arithmetic type. Callers must account for intermediate overflow. Integral
`floor`, `ceil` and `round` [use a two-word product](../lib/c++/include/__cf/chrono_arithmetic)
and retain the remainder. This lets them select the adjacent tick without
adding one to an exact maximum or negating the most negative count.
At a midpoint, `round` chooses the even tick. For a floating destination,
directed rounding can step to the neighboring representable value.
Floating calculations share the [target precision limits](math.md).

The [native reference test](../tests/programs/chrono_durations.cpp)
splits counts into complete groups and residual ticks before scaling.
It checks duration and time point operations against that independent
calculation in 65,536 cases at each optimization level.

## Literals and units

The six [duration suffixes](../lib/c++/include/__cf/chrono_literals)
use the corresponding predefined duration for integers and a
`long double` representation for floating literals. Ordinary overload
lookup distinguishes `"hello"s` from `42s` with both literal namespaces
visible. Stream output uses `us` for microseconds and decimal ratio
components for unnamed periods. The width applies to the entire value.

[time.duration.literals](https://timsong-cpp.github.io/cppwp/n5050/time.duration.literals)
requires a diagnostic for an overflowing integer duration literal even
in an unevaluated operand. The implementation attribute
`[[cfcpp::literal_max(N)]]` after the parameter list of an integer literal
operator declares an inclusive nonnegative constant limit. The
[literal parser](../src/front/literal.cpp) checks the operand against the
selected overload and reports `E.literal.range` at the token. An explicit
call of the function can still take a runtime argument. A conflicting
declaration or invalid limit reports `E.literal.limit`.
