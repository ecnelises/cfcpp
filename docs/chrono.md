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

## Time zones

The [database](../lib/c++/include/__cf/zone_database) contains the 345 zones
and 253 links in [IANA tzdata 2026f](https://data.iana.org/time-zones/releases/tzdata2026f.tar.gz)
with the standard geographic inputs, `etcetera`, `factory` and `backward`.
This selection omits optional `backzone` records. Names and links are
sorted separately. Each alias resolves to the same object as its target.
The program uses its embedded snapshot for its lifetime. In the terminology
of [time.zone.db.remote](https://timsong-cpp.github.io/cppwp/n5050/time.zone.db.remote),
the remote version stays equal to the local version. Reloading returns the
current database with all references and iterators intact. Updating the
snapshot requires regenerating the tables and recompiling the program.

[Generation](../scripts/zone_data.py) checks the release digest and passes
the selected text inputs to the host `zic -b slim`. The generator reads the
64-bit [TZif](https://www.rfc-editor.org/rfc/rfc9636.html) timestamps and
uses Python's `zoneinfo` to obtain the corresponding offsets and
abbreviations. TZif records a daylight flag. The `save` member is an
estimate based on `dst()` rounded to minutes. Local conversions always use
the full UTC offset in seconds, including historical offsets.

[The tables](../lib/c++/include/__cf/zone_data) use six-bit digits starting
at ASCII `0`, most significant first. A zone record contains a counted
name, a transition span, an initial type, a rule index and, for recurring
zones, the time at which the footer takes effect. Each transition uses six
digits for the biased second and two for the type index. The 12-character
type record contains the offset, daylight adjustment and abbreviation.
The 18-character rule record holds two types and two calendar rules with
UTC times relative to midnight. A final TZif marker can have the same type
as its predecessor. The generator retains this boundary separately so
future rules cannot affect dates before the marker.

[System-time queries](../lib/c++/include/__cf/zone_lookup) use binary
search and evaluate recurring rules in adjacent years as needed.
Local-time queries walk the intervals within one day of the wall time.
The [conversion functions](../lib/c++/include/__cf/time_zone) return
the selected instant in an overlap and the common transition in a gap.
Without a choice they throw the corresponding exception and describe
both sides of the transition. Comparisons between full-width signed
durations with different periods use two-word products. This allows
comparisons of a subsecond point with an unbounded interval endpoint
without overflowing a signed tick count.

### Zoned times

A [zoned time](../lib/c++/include/__cf/zoned_time) stores a zone handle and
an instant at the common precision of the requested duration and seconds.
The default handle refers to UTC. A [custom handle](../tests/conformance/cases/library/chrono-zoned-traits.cpp)
can supply different defaults and name lookup through `zoned_traits`.
Construction from a local time uses the selected zone to resolve the
instant. Changing the zone of an existing timestamp preserves the instant
even when the new local time occurs twice. Assignment from a system or
local time keeps the existing zone.

### Platform selection

[`current_zone()`](../lib/c++/include/__cf/zone_current) honors an IANA
name or a zoneinfo path in `TZ`, including a leading colon. Unrecognized
names and arbitrary POSIX rule expressions can cause `runtime_error`.
Linux and Darwin also read the target of the `/etc/localtime` symlink.
A copy of a TZif file alone cannot identify a unique name. The VM
[imports the configured name](../src/ir/vm_time.cpp) as a read-only
string. The guest supplies no file name or environment variable key.

Windows uses [GetDynamicTimeZoneInformation](https://learn.microsoft.com/en-us/windows/win32/api/timezoneapi/nf-timezoneapi-getdynamictimezoneinformation)
and [Unicode CLDR 48](https://unicode.org/cldr/charts/48/supplemental/zone_tzid.html)
world defaults for the 139 Windows keys. The default mapping can differ
from a specific territory's mapping. Local overrides of daylight rules
are outside the embedded database. See the [Unicode license](../licenses/Unicode.txt).

### Rebuilding and checking the data

The generated headers are checked in. An ordinary build needs no downloads.
To regenerate from local copies, run

```sh
python3 scripts/zone_data.py --archive tzdata2026f.tar.gz
python3 scripts/windows_zones.py --source windowsZones.xml
make zone-diff ZONE_FLAGS='--archive tzdata2026f.tar.gz'
```

Without a local input the scripts download the pinned release and verify
its digest. The [differential test](../tests/zone_diff.py) compares native
output against Python's TZif reader. It checks both boundaries of gaps
and overlaps and discovers future changes independently by probing the
reference clock. The 2026f run exercises 75,093 samples per optimization
level, including dates in 2038, 2100, 2400 and 9998.

## Parsing

[`from_stream` and `parse`](../lib/c++/include/__cf/chrono_parse) accept
durations, the seven calendar types with input overloads, and system, file,
local, UTC, TAI and GPS time points. The manipulator passes its arguments
to an unqualified `from_stream`, including the typed null pointer in the
[offset-only overload](../tests/conformance/cases/library/chrono-parse-adl-extra.cpp).
Only a temporary manipulator can be extracted. This limits the lifetime of
its reference to a format string.

The [scanner](../lib/c++/include/__cf/chrono_parse_scan) reads directly
from the stream buffer after constructing an unformatted input sentry.
Numeric widths limit consumption. The locale supplies whitespace
classification and the decimal separator. Month names, weekday names,
AM and PM and composite date formats currently use the classic locale.
Alternative representations use the same digits and names. For `%S` the
default width of an integral duration uses the fractional digit count
of `hh_mm_ss`, following the interpretation discussed in
[LWG 3962](https://cplusplus.github.io/LWG/issue3962). Floating
representations allow up to `max_digits10` fractional positions by
default. The decimal accumulator retains up to 18 fractional digits.

[Field validation](../lib/c++/include/__cf/chrono_parse_fields) checks
redundant fields and reconciles dates given by month and day, day of
year, ISO week or Sunday and Monday week numbers. A failed conversion
leaves the destination unchanged. The offset is subtracted before
validating an inserted UTC second. Local times keep their wall time.
An abbreviation is an output string and does not select a time zone.
Integral tick conversion truncates toward zero and checks the result
before storing it. The intermediate whole seconds must fit a signed
64-bit integer.

Run `make chrono-parse` to [compare native results](../tests/chrono_parse.py)
with Python calendar data for all 146,097 days from 1800 through 2199.
Each date has four independent calendar inputs and a timestamp with
microseconds and an offset.

## Formatting

The [chrono formatters](../lib/c++/include/__cf/chrono_format) reuse the
[formatting library](format.md) for argument indexing, dynamic dimensions,
Unicode padding, and the output iterator. A wrapper preserves the source
of a local reading when its abbreviation and offset are known.

~~~cpp
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto t = sys_days(2024y / July / 4) + 12h + 30min;
  zoned_time local("America/New_York", t);
  auto text = std::format("{:%F %T %Z %Ez}", local);
  return text == "2024-07-04 08:30:00 EDT -04:00" ? 0 : 1;
}
~~~

The [parser](../lib/c++/include/__cf/chrono_format_spec) checks the
conversion letter, modifier and information available from the argument
type. A duration cannot provide a weekday. An indexed weekday can supply
its weekday even if the index is invalid. Following the interpretation in
[LWG 3856](https://cplusplus.github.io/LWG/issue3856), a month and the
`last` marker alone cannot supply a day number. Value-dependent errors,
such as a missing abbreviation passed to `local_time_format`, throw
`format_error` during output.

[Field extraction](../lib/c++/include/__cf/chrono_format_fields) splits
integral durations into whole days and the time of day using unsigned
magnitudes. This handles a [minimum signed count](../tests/conformance/cases/library/chrono-format-min.cpp)
without overflow. The `%j` field reports the day count and `%H` the hour
within that day. A separate `hh_mm_ss` object retains its stored hours.
A negative duration or `hh_mm_ss` places one sign before the first
conversion as specified in [time.format](https://timsong-cpp.github.io/cppwp/n5050/time.format).
For a floating duration, this implementation follows the proposal in
[LWG 4560](https://cplusplus.github.io/LWG/issue4560) and uses a fixed
number of fractional digits for an explicit precision on the default
output or `%Q`. The period determines the number of fractional digits
for `%S`. Implementations differ on these details.

The [renderer](../lib/c++/include/__cf/chrono_format_render) shares week
calculations, classic names and composite conversions with `strftime`.
The `L` option uses the formatting locale for numeric output and the
decimal separator. Alternate era, localized names, and alternative digit
sets still use classic spellings. The clock and calendar representations
retain their existing range limits. User-defined duration representations,
non-finite floating times and combinations of invalid date fields need
further work.

The native [format test](../tests/programs/chrono_format.cpp) compares
each date in a four-century cycle with separately generated Python dates,
including ISO weeks, both week origins, and local timestamps with offsets
crossing midnight. Run it with `make chrono-format`.
