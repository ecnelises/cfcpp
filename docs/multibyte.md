# Multibyte strings and wide characters

The C compatibility headers and their C++ counterparts share one
implementation. The selected language mode controls the
[header versions](https://timsong-cpp.github.io/cppwp/n5050/cuchar.syn)
and C23 integer extensions. The UTF-8 code-unit functions are already
part of the [C++20 interface](https://timsong-cpp.github.io/cppwp/n4861/cuchar.syn).

## Character model

| Target | `char` | `wchar_t` | `wint_t` |
|---|---|---|---|
| x86-64 Linux | signed | signed 32 | unsigned 32 |
| AArch64 Linux | unsigned | unsigned 32 | unsigned 32 |
| RISC-V Linux | unsigned | signed 32 | unsigned 32 |
| AArch64 Darwin | signed | signed 32 | signed 32 |
| x86-64 and AArch64 Windows | signed | unsigned 16 | unsigned 16 |

The preprocessor, character literal decoder, integral promotions and
[integer limits](../lib/c++/include/cstdint) use these target choices.
The library owns the contents of `mbstate_t`. An all-zero state is initial.
Copying the state copies the entire pending sequence. Do not pass a
partially filled state to converters from a different runtime.

## Locale selection

The initial C locale is `C`. The names `C` and `POSIX` select the classic
locale. `C.UTF-8` and `C.utf8` select UTF-8. The latter
locale retains classic numeric punctuation, collation, case conversion,
character classification and monetary conventions. There is no dependency
on installed host locale data. An empty name uses the environment. Hosted
native builds check `LC_ALL`, `LC_CTYPE` and `LANG` in that order on the
first query and recognize a UTF-8 codeset suffix. Other encodings and
the isolated VM select the classic locale. The [C locale interface](../lib/c++/include/clocale)
returns a restorable name when different categories use different locales.
Installing a named C++ global locale updates the associated C categories.
Installing a locale with user-supplied facets leaves the C locale alone.

`MB_CUR_MAX` follows `LC_CTYPE`. It is one in the classic locale and four
in the UTF-8 locale. [The restartable converters](../lib/c++/include/cuchar)
validate each byte before retaining a prefix. They reject overlong input,
surrogates and scalars above U+10FFFF. Each conversion function has its own
implicit per-thread state for a null state pointer.

| Result as `size_t` | Meaning for restartable input |
|---|---|
| Positive | Bytes consumed from this call |
| 0 | A null character |
| -1 | An encoding error with `errno == EILSEQ` |
| -2 | An incomplete multibyte sequence |
| -3 | A pending UTF-8 or UTF-16 code unit emitted without consuming input |

`mbrtowc` needs to represent its result in a single `wchar_t`. On Windows
it reports an encoding error for supplementary characters. Use
`mbrtoc16` and `c16rtomb` to process a pair of UTF-16 code units.
[The C++ wide stream buffers](streams.md#locale) can also transfer pairs.

## Identifying encodings

The [C++26 text encoding interface](https://timsong-cpp.github.io/cppwp/n5050/text.encoding)
identifies the ordinary literal encoding as UTF-8. `environment()` uses
the same cached selection as the empty locale name, regardless of later
`setlocale` calls. `locale::encoding()` follows the locale's character
classification category. The classic locale reports US-ASCII.

[The generated index](../lib/c++/include/__cf/encoding_data) covers 256
encodings and 882 spellings from the
[IANA registry](https://www.iana.org/assignments/character-sets/character-sets.xhtml),
including the additional alias `ASCII` and excluding MIBenum 33 and 34.
The first name in each alias range is the primary name. Objects constructed
from a string keep the supplied spelling. Lookup, hashing and comparison
of unregistered names ignore case, punctuation and leading zeros in
numeric runs. Recognizing an encoding does not install a transcoder for it.

[The generator](../scripts/encoding_data.py) checks the registry digest
and rejects collisions between normalized names from different entries.
To verify the checked-in files from a local registry snapshot, run

~~~sh
python3 scripts/encoding_data.py --check --source character-sets-1.csv
python3 tests/run.py build/bin Source.test_text_encoding
~~~

## Numeric conversions

[The integer and real parsers](../lib/c++/include/__cf/number_parse)
accept either narrow or wide input. The C functions return a stop pointer
and set `ERANGE` for a range error. Integer overflow saturates the result
but still advances through all matching digits. C++ string conversions
translate failed parses and range errors to exceptions. Real conversions
share the digit and rounding code used by `from_chars`. Long double
currently uses binary64 precision. The implementation handles the
classic decimal point and round-to-nearest with ties to even.

The [integer formatting macros](../lib/c++/include/__cf/int_format) match
the widths in `<cstdint>`, including the target-specific spelling of
64-bit integers. C++26 adds the binary conversions and the `0b` prefix in
integer input with base zero or two. See the [formatted I/O notes](cstdio.md)
for the behavior of the target byte runtimes.

## Checks

~~~sh
python3 tests/run.py build/bin Source.test_multibyte Source.test_wide_numbers
python3 tests/conformance/run.py --bin build/bin --targets vm,host --strict \
  --filter 'library/(cuchar-|cwchar-|cwctype-|clocale-|cinttypes-|cstdint-|cstdlib-parse-)|language/unicode-wide-sign'
~~~

[The scalar test](../tests/programs/multibyte.cpp) encodes all 1,112,064
Unicode scalar values independently and splits their UTF-8 source at each
possible byte boundary. It checks pending output, return values, state
transitions and round trips. [The numeric test](../tests/programs/wide_numbers.cpp)
compares wide formatting with the host byte functions and checks bitwise
recovery from hexadecimal and decimal text for 8,192 finite inputs.
