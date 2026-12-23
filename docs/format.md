# Formatting

The narrow and wide overloads in [`<format>`](../lib/c++/include/format)
use the same parser as [`<print>`](../lib/c++/include/print) and
[stream printing](../lib/c++/include/__cf/ostream_print).
For example, an integer representation can reuse the standard field
grammar, including argument references in nested fields.

~~~cpp
#include <format>

struct Ticket {
  int number;
};

template <> struct std::formatter<Ticket> : std::formatter<int> {
  auto format(const Ticket &t, std::format_context &ctx) const {
    return std::formatter<int>::format(t.number, ctx);
  }
};

int main() {
  return std::format("{:0{}x}", Ticket{42}, 5) == "0002a" ? 0 : 1;
}
~~~

## Arguments and specifications

A [parse context](../lib/c++/include/__cf/format_parse) holds the position,
numbering mode and next implicit argument index. Checked string construction
calls the selected formatter's `parse` on a description of the argument
types. Runtime formatting uses the same entry point on actual arguments.
A diagnostic during immediate evaluation and a `format_error` at runtime
can therefore report the same invalid field. C++26 adds
[`dynamic_format`](https://timsong-cpp.github.io/cppwp/n5050/format.syn),
dynamic type checks, member visitation, and constant evaluation for
supported formatters.

[Argument storage](../lib/c++/include/__cf/format_value) retains the
promoted alternatives for visitation. User types have a handle with an
object address and a callback specialized for the destination context.
The callback prefers formatting a const object when that overload is
available. Keep the argument store and referenced objects alive when
passing a `format_args` view to a later call. For example, changes to a
[bit proxy or a null-terminated character array](../tests/conformance/cases/library/format-storage-references.cpp)
can be observed between argument collection and formatting.

Starting in C++23 [tuple](../lib/c++/include/__cf/format_tuple) and
[range](../lib/c++/include/__cf/format_range) formatters can delegate to
the formatter for each element. A range is traversed once. Its outer
width is applied after rendering all the elements. A map uses key and
value punctuation, and a character range supports both string and escaped
string presentations. The tests include [nested widths](../tests/conformance/cases/library/format-range-nested.cpp),
[custom brackets](../tests/conformance/cases/library/format-range-delegate.cpp)
and [single-pass input](../tests/conformance/cases/library/format-range-stream.cpp).

## Unicode and precision

Field widths use the [standard format specification](https://timsong-cpp.github.io/cppwp/n5050/format.string.std)
and the first scalar of each extended grapheme cluster. The
[boundary state](../lib/c++/include/__cf/format_unicode) implements
[UAX #29 for Unicode 15.1](https://www.unicode.org/reports/tr29/tr29-43.html).
It keeps regional indicator parity and tracks the suffixes needed for
Indic conjuncts and emoji joined with U+200D. Fill counts refer to copies
of a single scalar value even when the scalar requires several code units.

[Debug presentation](https://eel.is/c++draft/format.string.escaped)
distinguishes Unicode escapes from escapes for malformed code units.
Invalid input outside debug presentation is preserved, with one column
per invalid code unit. A generated table packs the end of each interval,
break classes, width and escape properties into a 32-bit word. The
[generator](../scripts/unicode_data.py) uses the same pinned archive
and [license](../licenses/Unicode.txt) as the [frontend](unicode.md).

~~~sh
make format-unicode UCD_ARCHIVE=/path/to/UCD.zip
make conformance TEST_FLAGS='--strict --filter "/(format|print|vector-bool-format)"'
~~~

The first command checks single-scalar width and escaping for every
Unicode scalar value. It also tests the prefix returned for each precision
from zero through the full width of each sequence in the Unicode grapheme
break test file, at both optimization levels.

## Current limits

Output is accumulated in a temporary string. Bounded output writes
at most the requested number of code units but still allocates storage
for the full result. Floating conversion uses the runtime decimal and
hexadecimal writer and currently shares binary64 precision for `double`
and `long double`. Locale support follows the [stream facilities](streams.md).
Coverage of constant evaluation, formatter constraints, exception paths,
and the full set of library specializations is incomplete.
