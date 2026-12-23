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

## Clocks

[`system_clock`](../lib/c++/include/__cf/chrono_clocks) uses signed
nanoseconds since 1970-01-01 00:00:00 UTC, excluding leap seconds.
`time_t` uses signed seconds. Conversion to seconds truncates toward the
epoch, including for negative counts. A timestamp must fit the destination
representation. In particular the range of a nanosecond time point is
smaller than that of a calendar date. The distinct `file_clock` uses the
same epoch and converts through `to_sys` and `from_sys` without changing
the duration. `high_resolution_clock` names `steady_clock`.

| Target | Wall clock | Steady clock |
|---|---|---|
| Linux and VM | [`CLOCK_REALTIME`](https://man7.org/linux/man-pages/man3/clock_gettime.3.html) | `CLOCK_MONOTONIC` |
| Darwin | [`clock_gettime`](https://github.com/apple-oss-distributions/Libc/blob/main/include/_time.h) with ID 0 | `clock_gettime` with ID 6 |
| Windows | [`GetSystemTimePreciseAsFileTime`](https://learn.microsoft.com/en-us/windows/win32/api/sysinfoapi/nf-sysinfoapi-getsystemtimepreciseasfiletime) | [`QueryPerformanceCounter`](https://learn.microsoft.com/en-us/windows/win32/api/profileapi/nf-profileapi-queryperformancecounter) |

The [clock adapter](../lib/c++/include/__cf/clock) translates FILETIME
ticks from the 1601 epoch and scales the fractional part of the performance
counter with a two-word product. The linker builds import archives from the
UCRT and [Kernel32](../lib/runtime/windows/kernel32.def) definitions when
linking a hosted Windows executable without an external sysroot.
The [test model](../tests/runtime_model.py) provides the selected imports
for PE and Mach-O execution under Unicorn. Testing against those models
does not establish behavior on a live Windows or macOS system.

## C time functions

[`<ctime>`](../lib/c++/include/ctime) and
[`<time.h>`](../lib/runtime/include/time.h) share their types and
functions. [C++26](https://timsong-cpp.github.io/cppwp/n5050/ctime.syn)
adds `gmtime_r`, `localtime_r`, `timegm`, `timespec_getres` and the
time header version macro. This implementation also supplies the
optional `TIME_MONOTONIC` base. The older [deprecated formatting
functions](https://timsong-cpp.github.io/cppwp/n5050/depr.ctime) continue
to share a static character buffer.

[UTC conversion](../lib/c++/include/__cf/time_conversion) uses the
proleptic Gregorian calendar. Local conversions and `clock()` use the
target C runtime, with its platform-specific date range, time zone
configuration and clock semantics. The VM copies individual fields
and time zone abbreviations into checked guest storage. The
[transition test](../tests/programs/local_time.cpp) checks both sides of
a spring gap and autumn overlap with explicit time zone rules. The
[formatter](../lib/c++/include/__cf/time_format) handles the C locale
including ISO week years, alternate modifiers and complete-field widths.
Other locale data and platform-specific formatting extensions remain
outside this implementation.

## Civil dates and time of day

The [calendar fields](../lib/c++/include/__cf/chrono_fields) compose
with `/` to form [dates](../lib/c++/include/__cf/chrono_dates). Month
and year arithmetic preserves the day field. For example, adding one
month to January 31 can produce a February date with `ok() == false`.
Conversion to `sys_days` with a valid year and month counts from the
first of the month. The indexed and last-weekday forms compute their
offsets from the first and last days respectively.

[The cycle test](../tests/programs/calendar_cycles.cpp) walks two complete
400-year cycles, one before year zero and one starting in 2000. It checks
the day number, weekday, occurrences within each month and both system
and local dates. Run `make calendar-range` to check the round trip for all
23,936,166 days in years −32767 through 32767 against an independent
month table.

[`hh_mm_ss`](../lib/c++/include/__cf/chrono_hms) splits an integral count
using unsigned magnitude and a two-word product. The fractional width
follows [time.hms](https://timsong-cpp.github.io/cppwp/n5050/time.hms),
with six digits for a period that needs more than eighteen decimal places
or has a repeating expansion. [Timestamp conversion](../lib/c++/include/__cf/chrono_stamp)
uses the quotient and remainder to avoid forming the preceding midnight
in nanoseconds near the lower limit. [Stream insertion](../lib/c++/include/__cf/chrono_output)
uses the C locale for weekday and month names, honors the stream's decimal
point and applies padding to the complete field. C++26 adds calendar
hashing.

## Atomic time scales and clock conversions

[`utc_clock`](../lib/c++/include/__cf/chrono_atomic) counts the inserted
seconds since 1970. TAI counts from 1958-01-01 and GPS from 1980-01-06.
All three read the system clock through `utc_clock::from_sys`. A system
clock without a distinct leap-second tick cannot observe that interval
directly. A UTC time point constructed inside the interval still prints
a seconds field of 60 with the original fraction.

The [table](../lib/c++/include/__cf/chrono_leap) contains the 27 positive
insertions through [IERS Bulletin C 72](https://hpiers.obspm.fr/iers/bul/bulc/bulletinc.dat).
Its entries are the effective dates from the
[IANA leap second list](https://data.iana.org/time-zones/tzdb/leap-seconds.list)
in Unix seconds. The initial TAI offset is separate. For a UTC query,
binary search adds the preceding insertion count to each date. Every
point within an insertion maps to the last representable system tick
before midnight. The [native test](../tests/programs/leap_cycles.cpp)
checks 248,913 points against the calendar dates, including the nanosecond
on either side of each boundary. A future negative leap second would
require changes to this positive-insertion model.

The comparison operators of `leap_second` are hidden friends following
the suggestion in [LWG 4139](https://cplusplus.github.io/LWG/issue4139).
The namespace-scope declaration in the draft makes its own constraint
participate when comparing two system times. Argument-dependent lookup
finds the hidden friends for comparisons involving a leap second. A
qualified function call cannot name those friends directly.

[`clock_cast`](../lib/c++/include/__cf/chrono_cast) selects the shortest
valid expression in [time.clock.cast.fn](https://timsong-cpp.github.io/cppwp/n5050/time.clock.cast.fn).
It checks a direct conversion first, then paths via the system clock or
UTC, then paths using both clocks. Equal best lengths are ambiguous.
User specializations of `clock_time_conversion` participate in each
step and can change the duration type.
