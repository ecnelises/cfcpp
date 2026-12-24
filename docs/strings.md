# Strings, Views, and Numeric Conversions

[`basic_string`](../lib/c++/include/string) and [`basic_string_view`](../lib/c++/include/__cf/string_view) use the character type and `char_traits` of the target platform. The terminating character of an empty string is always readable. A view represents a sequence with a length and does not guarantee a null character at the end. Comparison, search, and copy operations all handle embedded null characters.

## Freestanding C strings

The [freestanding operations](https://timsong-cpp.github.io/cppwp/n5050/cstring.syn)
in `<cstring>` and `<string.h>` work without linking a target C runtime.
[The byte primitives](../lib/c++/include/__cf/freestanding_string)
compare unsigned bytes and select the direction of an overlapping
move using the flat address space of the native targets. Hosted builds
use the corresponding libc functions. The checked VM tracks pointer
provenance and initialization across a copy and diagnoses overlapping
`memcpy` ranges.

## Comparisons

The [view comparisons](https://eel.is/c++draft/string.view.comparison)
deduce the character type and traits from the first view. The second
parameter uses `type_identity_t`, so an owning string or another type
convertible to a view can appear on either side through the usual
comparison rewrites. Both [string](https://eel.is/c++draft/string.cmp)
and view operators are [non-member functions](../tests/conformance/cases/library/text-compare-qualified.cpp)
that callers can also name directly.

## Storage and Modification

Strings reserve space for `15 / sizeof(CharT)` characters plus a terminating character within the object. Short strings do not store a pointer to themselves, facilitating constant initialization. Long strings use `allocator_traits` to allocate space including the terminating character and explicitly begin the lifetime of the characters. In accordance with [string.require], the construction and destruction of characters do not invoke the allocator's `construct` or `destroy` hooks.

Copy construction call `select_on_container_copy_construction`. Assignment and swap queries correspond to the propagation attributes. Move with allocator copies characters when resources are not equal. `std::pmr` Each string alias uses [polymorphic memory resource](memory-resources.md).

`assign`, `replace`, `append`, and `insert` share a common modification logic. When growth requires reallocation, the prefix, input, and suffix are first copied to a new buffer, after which the old allocation is released. For in-place growth, the suffix along with the terminating character is shifted to the right. If the input intersects with the original suffix, the input is divided into the portion that remains in its original location and the portion that has been moved, and these are read separately. Overlap detection relies solely on pointer equality comparisons to avoid performing size comparisons on unrelated array pointers during constant evaluation.

## Checked buffer

For built-in character types, addresses exposed by `data()`, `c_str()`, subscripting, and iterators carry their accessible range and terminator byte width in the VM and constant evaluator. The readable and writable range includes one terminator character. Writing `CharT()` back at that position is valid, and writing a nonzero byte reports `E.vm.ub.precondition`. The checks cover scalar writes, reference passing, `memcpy`, `memmove`, and `memset`. Under [string.accessors], callers can access only the current string contents and the terminator. Private capacity reserved by `reserve` does not extend the accessible range. Library code that changes the length or performs `resize_and_overwrite` uses the private buffer.

[The constant evaluation strategy](../tests/checked.py)also rejects writes that would corrupt the terminating character. According to paragraph 4 of expr.const.core in [N5050](https://timsong-cpp.github.io/cppwp/n5050/expr.const.core#4), for undefined behavior specified only by library clauses, other implementations may make different choices. This strategy is not part of the reference compiler scoring. It has not been fully tracked whether old pointers become invalid after edits that do not involve reallocation.

## Version differences

| Features | C++20 | C++23 | C++26 |
|---|---|---|---|
| `starts_with`, `ends_with`, View Iterator and Sentinel Construction | Yes | Yes | Yes |
| `contains`, range construction and range modification, `resize_and_overwrite` | None | Yes | Yes |
| Removal overloads for constructing a string or view from `nullptr_t` | None | Yes | Yes |
| Deprecated no-argument `reserve()` | Yes | Yes | Remove |
| `subview`, String and View Direct Concatenation | None | None | Yes |
| Integers `to_string` and `to_wstring` can be used in constant evaluation | No | No | Yes |
| `to_string(42.25)` | `42.250000` | `42.250000` | `42.25` |

[Numeric conversion](../lib/c++/include/__cf/string_number) checks the target type's range bit by bit for integers, including the minimum negative value and Windows 32-bit `long`. It throws `invalid_argument` and `out_of_range` for invalid input and overflow, respectively. The end position is written only after a successful conversion. The floating-point path reuses the target library's decimal and hexadecimal parsing and formatting code. Currently, only the C locale is covered, `long double` uses binary64, and other floating-point environments and all locale rules still need to be completed.

## Verification

~~~sh
make string-edits STRING_FLAGS='--standard 26 --count 1024 --native'
python3 tests/conformance/run.py --targets vm,host --levels 0,2 \
  --filter '/text-' --strict
~~~

[independently verifies](../tests/string_edits.py) by computing `s[:pos] + (s + b'\0')[first:last] + s[stop:]` using immutable Python byte strings, checking the returned object, length, capacity lower bound, and terminator character byte by byte. The start and end positions of modifications and the source interval are exhaustively tested for fixed content of lengths 0 to 4, followed by random inputs of varying lengths generated with a fixed seed. `--native` adds native execution. The report `build/string-edits.json` records the seed, generated source code, and compiler summary. The `--count` in the command line only controls the number of random inputs.

Strict testing also covers out-of-bounds access, empty string access, invalidated pointers, state after allocation failure, and version-restricted illegal calls. All constraint combinations for custom pointers, iterators, allocators, and character traits have not yet been fully verified. The range feature macros will not be declared as a whole until all relevant container implementations are complete.
