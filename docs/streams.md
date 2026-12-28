# Streams, Locales, and Character Conversions

[Example streams.cpp](../examples/streams.cpp) extracts quoted item names and multiple income and expense entries line by line. It uses `std::quoted` to handle escapes, employs a custom `numpunct` to configure three-digit grouping, and utilizes `osyncstream` to commit the output in a single operation at the end of each line.

~~~sh
printf '%s\n' '"North pier" 1200 42 -8' '"Seattle" -2200 7' |
  cfcpp -std=c++23 --run --stdin=- --json examples/streams.cpp
~~~

`stdout` decodes to

~~~text
"North pier" = 1,234
"Seattle" = -2,193
~~~

## Data path

| Components | Implementations and checks in this project |
|---|---|
| [ios](../lib/c++/include/ios) | `ios_base` saves the format, locale, extended storage, and callback chain. `basic_ios` maintains the associated buffer, stream state, exception mask, and bound stream. `copyfmt` sends the corresponding events before and after replacing the format and callbacks. |
| [streambuf](../lib/c++/include/streambuf) | A read-write region has a start point, a current position, and an end point. Single-character and bulk operations first use the available interval, then delegate to virtual functions, preserving the count of partially transferred data. |
| [istream](../lib/c++/include/istream) and [ostream](../lib/c++/include/ostream) | sentry is responsible for stream state, binding stream flushing, and formatting leading whitespace for input. Numeric fields are delegated to [num_get](../lib/c++/include/__cf/num_get) and [num_put](../lib/c++/include/__cf/num_put). Unformatted input records `gcount`. |
| [sstream](../lib/c++/include/sstream) | Distinguishes the current write pointer from the end of the valid character sequence. Overwriting existing characters does not truncate the string. Pointers are rebound by offset after moving, reallocation, and swapping. C++26 includes overloads for constructing from and setting the content of objects convertible to `string_view`. |
| [spanstream](../lib/c++/include/spanstream) | Starting with C++23, external fixed-length ranges are supported, and a failure is reported if the range is filled. For write-only buffers, `end` uses the length of the data written. For buffers that are both read and written, `end` uses the length of the entire range. |
| [fstream](../lib/c++/include/fstream) | Open and position files through the [target C file interface](cstdio.md). Output streams automatically append `out`, while input streams append `in`. Support for `noreplace` in C++23 is provided. The conversion area records the byte position and conversion state of the next unconsumed character, which are restored together during positioning. |
| [syncstream](../lib/c++/include/syncstream) | Each wrapper stream accumulates characters independently. The `emit` sharing the same destination buffer transfer characters and handle deferred flushing within the same lock. The lock belongs to the destination object and is retained when the buffer contents are swapped. |
| [iostream](../lib/c++/include/iostream) | The eight standard streams are connected to the target C streams via the [stdio adapter](../lib/c++/include/__cf/stdio_buffer). Narrow-character lookahead returns bytes using `ungetc`, while wide-character lookahead retains the decoded characters. |

## Locale

[locale](../lib/c++/include/__cf/locale) stores user-supplied facet replacements in a shared table. Default construction and changes to the global locale use the same mutex. Each shared table retains facet references. When a facet specifies an external lifetime, the caller manages it. The [named locales](multibyte.md#locale-selection) support `C`, `POSIX` and `C.UTF-8`. An empty name selects the environment locale. Character classification and case conversion primarily cover the basic execution character set. The implementation provides `ctype`, `collate`, `numpunct`, `num_get`, `num_put`, and parts of `codecvt`, with replacement supported for some facets. Localized numeric output shares the [grouping logic](../lib/c++/include/__cf/numeric_locale) between streams and the `L` format option in `format`.

The C++ library selects UTF-8 as the default external encoding for wide streams. The wide standard streams share orientation and lookahead with the [C file interface](cstdio.md#wide-streams). A supplementary plane character on Windows corresponds to two 16-bit `wchar_t`, while other implemented targets correspond to one 32-bit unit. Conversion checks for illegal prefixes, overlong encodings, surrogates, code point upper bounds, and output range capacity. [Truncated input](../tests/conformance/cases/library/iostream-unicode-short.cpp) directly specifies raw bytes. [Test tools](../tests/conformance/README.md) explicitly mark test cases that depend on this encoding.

## C++20 and C++23 compatibility

The [Unicode conversion facets](../lib/c++/include/codecvt) support
UTF-8, UTF-16 byte order, optional byte order marks and a maximum
permitted code point. The conversion state tracks the selected byte order
and whether each direction has processed its header. A file containing
only a byte order mark is complete. A partial character at the end of a
file is a conversion error. For a two-byte element type, `codecvt_utf8`
uses UCS-2 and `codecvt_utf8_utf16` accepts surrogate pairs.

[The string adaptor](../lib/c++/include/__cf/string_convert) owns its
facet and counts converted source elements. Supplying an initial state
retains changes across calls. With no explicit state, each call starts
fresh. [The buffer adaptor](../lib/c++/include/__cf/buffer_convert)
keeps incomplete input and pending external bytes across operations.
These facilities implement the
[deprecated conversions](https://timsong-cpp.github.io/cppwp/n4950/depr.conversions).

[The character-array streams](../lib/c++/include/strstream) use caller
storage or a growable buffer. Calling `str()` freezes a dynamic buffer.
Use `std::ends` to append a null terminator when one is needed. Calling
`freeze(false)` restores normal destruction and growth. A frozen array
surviving the stream must be freed by the caller with the corresponding
deallocator. `pubsetbuf` leaves the original storage in place.

The [append constructor](https://timsong-cpp.github.io/cppwp/n4950/depr.ostrstream.cons)
describes an array of `n` characters with an existing prefix, while the
[buffer constructor](https://timsong-cpp.github.io/cppwp/n4950/depr.strstreambuf.cons)
counts `n` writable characters *after* the prefix. Passing the full
length through would extend the put area past the supplied array.
Both stream wrappers limit writes to the remaining capacity. The
[boundary test](../tests/conformance/cases/library/strstream-app.cpp)
checks the byte following the array and the count of appended characters.

## Files and native handles

`basic_filebuf` uses C stream buffering. Calling `pubsetbuf(nullptr, 0)`
before I/O disables buffering. Other custom buffer requests leave the
C buffering strategy unchanged. Binary `char` streams use `fread` and
`fwrite` for [block transfers](../tests/conformance/cases/library/fstream-bulk.cpp)
when the conversion facet guarantees identity. Reads first consume
any lookahead and retain the last byte for putback. Text streams keep
the position returned by the C runtime for each decoded character.
After an unsuccessful lookahead at EOF, putback still refers to the
last decoded character. Tests cover [single and block reads](../tests/conformance/cases/library/fstream-putback-eof.cpp)
and [multibyte input](../tests/conformance/cases/library/fstream-wide-putback-eof.cpp)
followed by positioning or synchronization.

The active [conversion facet](https://timsong-cpp.github.io/cppwp/n5050/locale.codecvt.virtuals)
decides whether a wide code unit stands alone. A variable-width encoding
can leave one unit pending between writes. A failed continuation preserves
the prefix and the state of the last successful transfer. Tests cover
[custom single-unit mapping](../tests/conformance/cases/library/fstream-wide-unit.cpp),
[retry after a malformed continuation](../tests/conformance/cases/library/fstream-wide-retry.cpp)
and [moving a partial sequence with a header](../tests/conformance/cases/library/codecvt-legacy-file-prefix.cpp).

A stateful encoding can consume several shifts before delivering a character
or produce a character without consuming the next byte. File input records
the consumed prefix and returns lookahead to the C stream before exposing
the character. [Position and state](../tests/conformance/cases/library/fstream-input-shift.cpp)
therefore round-trip together. Conversion and [termination](../tests/conformance/cases/library/fstream-unshift-large.cpp)
use expandable byte storage. A facet requiring more pushback than the
underlying C stream supports can still cause a conversion failure.

When unread input remains, `sync` tries to seek back to the saved
position. A position inside a decoded UTF-16 surrogate pair can lack
a corresponding external file offset. In that case positioning can fail.
The file is closed even if the final conversion or flush throws.

| C++26 `native_handle_type` | Source |
|---|---|
| `int` for Linux and Darwin | `fileno` |
| Windows `void*` | Obtain the system handle via `_fileno` and `_get_osfhandle` |
| The guest of the VM `FILE*` | Only file objects from the current independent execution |

Obtaining a handle for a closed file violates the preconditions of [filebuf.members](https://timsong-cpp.github.io/cppwp/n5050/filebuf.members). [VM tests](../tests/conformance/cases/vm/fstream-closed.cpp) check `E.vm.ub.precondition`. Native Windows and Darwin tests employ an instruction simulator and a restricted [C stream model](../tests/stdio_model.py), while the permission, path encoding, newline, and handle inheritance behaviors of real operating systems still require verification.

## Verifiable differences

* [Hexadecimal floating-point field](../tests/conformance/cases/library/num-get-hexfloat.cpp) is checked against the character tables for the second phase in [N4861](https://timsong-cpp.github.io/cppwp/n4861/facet.num.get.virtuals) and [N4950](https://timsong-cpp.github.io/cppwp/n4950/facet.num.get.virtuals) respectively. The input `0x1a.bp+07p` stops at the first `p` in C++20, yielding a value of 26.6875. In C++23 and C++26, it reads the exponent and stops at the trailing `p`, yielding a value of 3416. The libstdc++ used by GCC 14 produces different results for these fields.
* [The stringbuf](https://timsong-cpp.github.io/cppwp/n4950/stringbuf.members) of two sequences shall return an empty view. [The test](../tests/conformance/cases/library/stringbuf-disabled.cpp) also checks for character retrieval failure. Verify that the original content and appended content are read out verbatim during expansion, allowing the implementation to retain different numbers of spare write positions.
* The `spanbuf` [initial position](https://timsong-cpp.github.io/cppwp/n4950/spanbuf.members) and [bidirectional stream relative end positioning](https://timsong-cpp.github.io/cppwp/n4950/spanbuf.virtuals) are respectively verified by [ate](../tests/conformance/cases/library/spanstream-ate.cpp) and [end-duplex](../tests/conformance/cases/library/spanstream-end-duplex.cpp). Discrepancies from the reference implementation are retained for review.

## Validation and Boundaries

~~~sh
python3 tests/conformance/run.py --bin build/bin --targets vm,host --strict \
  --filter '(^library/(ios-|iostream-|streambuf-|[io]stream-|stringbuf-|stringstream-|strstream-|spanstream-|syncstream-|fstream-|locale-|num-(get|put)-|codecvt-)|^vm/fstream-)' \
  --json build/streams.json --junit build/streams.xml
python3 tests/run.py build/bin Source.test_concurrent_streams_and_facets
~~~

[Native concurrency tests](../tests/programs/sync_threads.cpp) write to the same stream buffer concurrently using `std::thread`, verifying mutexes, flush counts, record boundaries, and the number of writes per thread. [Locale tests](../tests/programs/locale_threads.cpp) repeatedly swap global components and verify their lifecycles. The [VM scheduler](vm.md#guest-threads) can interleave guest calls. It exercises one execution order and cannot diagnose data races.

The following limitations also apply. `sync_with_stdio(false)` records options and retains the shared C stream path. Full implementation of all standard stream concurrency guarantees, wide and narrow stream C direction rules, locale-specific named locales, currency, time, and message components, arbitrary stateful user encodings, all allocators, and exception boundaries is not provided. File stream constructors and `open` accept [file system paths](filesystem.md). See [formatting](format.md) for custom arguments, ranges, Unicode processing, and output limitations. Header file scanning alone or a specific set of programs does not constitute proof of standard conformance.
