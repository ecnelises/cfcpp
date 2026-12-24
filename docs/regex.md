# Regular expressions

[`<regex>`](../lib/c++/include/regex) provides narrow and wide expressions,
captures, matching, searching, replacement and token iteration. It uses
the [C++ grammars](https://timsong-cpp.github.io/cppwp/n4950/re.grammar)
and the [syntax flags](https://timsong-cpp.github.io/cppwp/n4950/re.synopt)
for the ECMAScript, basic, extended, awk, grep and egrep dialects.

The [compiler](../lib/c++/include/__cf/regex_compiler) builds an immutable
program shared by copies. Assignment compiles into separate storage, so
an invalid expression leaves the original program intact. Changing the
locale discards the compiled program. Expressions with `optimize` can use
a prefix table to locate overlapping occurrences of a leading literal
run. Counted repetitions have a single body and two bounds, even for
a [billion iterations](../tests/programs/regex_limits.cpp).

## Searching

The [interpreter](../lib/c++/include/__cf/regex_executor) keeps a cursor,
capture endpoints and repetition counters. A failed path restores the
registers changed since its last choice. A successful positive lookahead
keeps its captures and discards its internal choices. A negative assertion
discards its captures. Repetitions over a single code unit store the
remaining range of choices in one stack entry.

ECMAScript searches visit alternatives in source order. POSIX searches
compare successful paths at the same starting point by length, resolving
ties by earlier groups. A [nested group](../tests/conformance/cases/library/regex-nested-posix.cpp)
refers to its parent's last match, following the
[POSIX subexpression rules](https://man7.org/linux/man-pages/man3/regexec.3p.html).
`match_any` allows an earlier exit. A whole-sequence match considers
only paths reaching the end.

[Match results](../lib/c++/include/__cf/match_results) keep iterators into
the original input. Random-access iterators support direct offsets. Other
bidirectional iterators require a temporary index with one iterator per
position. The [match iterator](../lib/c++/include/__cf/regex_iterator)
retries a nonempty continuous search after an empty match, then advances
if necessary. Reported positions stay relative to the initial input.

## Bounds and verification

Group nesting is limited to 128 during compilation. A search has a budget
of 2,097,152 steps plus 128 per input code unit. Exceeding it throws
`error_complexity`. Storage for 262,144 simultaneous choices or 1,048,576
saved register values is the limit before `error_stack`. Ambiguous
patterns can reach these limits even on short input. The available
[locale facets](streams.md) limit named classes and collation. Arbitrary
multi-character collating ranges and all locale-specific POSIX behavior
remain open.

Run `make regex-diff REGEX_FLAGS='--length 10'` to compare full matches
and the endpoints of every capture from successive searches with
Python's ASCII engine on a common subset at both optimization levels.
The [generator](../tests/regex_diff.py) avoids expressions whose group
retention differs. Independent clause tests cover
[clearing repeated captures](../tests/conformance/cases/library/regex-clear.cpp),
[custom traits](../tests/conformance/cases/library/regex-custom.cpp),
[formatting](../tests/conformance/cases/library/regex-format.cpp)
and [POSIX alternatives](../tests/conformance/cases/library/regex-posix.cpp).
