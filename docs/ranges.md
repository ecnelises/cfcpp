# Ranges and Views

[`<ranges>`](../lib/c++/include/ranges) shares iterators, sentinels, range access functions, and borrowing rules with the [algorithm](algorithms.md). The following examples, starting from C++23, chain filtering, transformation, and target container construction together.

~~~cpp
#include <ranges>
#include <vector>

int main() {
  int a[] = {3, 10, 11};
  auto make = std::views::filter([](int x) { return x > 5; }) |
              std::views::transform([](int x) { return 2 * x; }) |
              std::ranges::to<std::vector>();
  auto values = a | make;
  return values[0] + values[1];
}
~~~

## Semantics of each phase

- [`filter_view`](../lib/c++/include/__cf/range_filter) The predicate is invoked only when the first element needs to be located. Forward ranges can cache the starting point, [requiring a re-search when copying the view](../tests/conformance/cases/library/view-filter-cache.cpp). Subsequent increments and decrements search along the underlying iterator for elements satisfying the predicate.
- [`transform_view`](../lib/c++/include/__cf/range_transform) performs the conversion upon dereferencing, preserving the reference category of the returned value. The underlying iterator concepts are computed separately from the traditional `iterator_category`. If the conversion object returns by value, it does not guarantee stable lvalue references to legacy algorithms.
- [`ranges::to`](../lib/c++/include/__cf/range_to) supports target types, class template deduction, and pipe closures for both. It attempts direct construction, `from_range` tag construction, legacy input iterator pairs, and element-wise addition in sequence. When elements cannot be implicitly converted but are still input ranges, it performs layer-by-layer conversion, such as for [three-dimensional arrays](../tests/conformance/cases/library/ranges-to-three-levels.cpp). [Move-only parameters](../tests/conformance/cases/library/ranges-to-move-bound.cpp) are forwarded from rvalue closures.

[N4950](https://timsong-cpp.github.io/cppwp/n4950/range.utility.conv) specifies the incremental addition path using `back_inserter` or `inserter`. [N5050](https://timsong-cpp.github.io/cppwp/n5050/range.utility.conv) selects in the order of `emplace_back`, `push_back`, `emplace`, and `insert`, allowing space to be reserved with `reserve_hint`. The tests separately check the priority of each candidate, hints without exact length, [cleanup after a conversion throws](../tests/conformance/cases/library/ranges-to-cleanup.cpp), and single-pass coroutine input.

## Matching endpoints

[`views::common`](../lib/c++/include/__cf/range_common) adapts a range
for an [algorithm that accepts two iterators of the same type](../tests/conformance/cases/library/view-common-legacy.cpp).
If the endpoints already have the same type, the result is
`views::all`. Otherwise the iterator must be copyable.

* For a sized random-access view, `end()` advances the starting iterator
  by the size. This [keeps a raw pointer](../tests/conformance/cases/library/view-common-sized.cpp)
  when the range starts with one.
* Other inputs store an iterator or sentinel in
  [`common_iterator`](../lib/c++/include/__cf/common_iterator). This path
  supports [single-pass input](../tests/conformance/cases/library/view-common-input.cpp).
  An [unsized pointer range](../tests/conformance/cases/library/view-common-unsized.cpp)
  retains forward iteration. Const and mutable access
  [can select different paths](../tests/conformance/cases/library/view-common-const.cpp).

The [C++20 constructor](https://timsong-cpp.github.io/cppwp/n4861/range.common)
can explicitly construct a base from `views::all`.
[C++23](https://timsong-cpp.github.io/cppwp/n4950/range.common)
conditions default construction on the base and the
[synopsis](https://timsong-cpp.github.io/cppwp/n4950/ranges.syn)
propagates its borrowing. [C++26](https://timsong-cpp.github.io/cppwp/n5050/range.adaptors#range.common)
forwards reserve hints for approximately sized ranges.

The values of `__cpp_lib_ranges` in the six specified headers follow
[N4861](https://github.com/cplusplus/draft/blob/n4861/source/support.tex#L616),
[N4950](https://github.com/cplusplus/draft/blob/n4950/source/support.tex#L653)
and [N5050](https://github.com/cplusplus/draft/blob/n5050/source/support.tex#L753).
The [C++26 reserve hint macro](https://github.com/cplusplus/draft/blob/n5050/source/support.tex#L773)
is available in `<ranges>` and `<version>`.

## Predicate prefixes

[`take_while` and `drop_while`](../lib/c++/include/__cf/range_while)
stop testing at the first failure. On `{1, 2, 5, 1}` with `x < 3`,
the former visits `1, 2` and the latter visits `5, 1`. Both work in
[constant evaluation](../tests/conformance/cases/library/view-while-constexpr.cpp)
and with [a single-pass generator](../tests/conformance/cases/library/view-while-generator.cpp).

* The take sentinel checks the end of the base before applying the
  predicate through a pointer into the view. Keep the view alive.
* The drop view searches in `begin()`. Forward bases
  [cache the first result](../tests/conformance/cases/library/view-drop-while-cache.cpp).
  Copying a view cannot leave an iterator into the original base.
  An [input-only base](../tests/conformance/cases/library/view-drop-while-input.cpp)
  has no such cache.

For [C++20](https://timsong-cpp.github.io/cppwp/n4861/range.take.while)
the predicate box can start empty and the two-argument constructors
allow copy-list-initialization. The [C++23 take](https://timsong-cpp.github.io/cppwp/n4950/range.take.while)
and [drop](https://timsong-cpp.github.io/cppwp/n4950/range.drop.while)
constructors require a default-initializable predicate for default
construction and make the two-argument overload explicit.
From the [C++23 synopsis](https://timsong-cpp.github.io/cppwp/n4950/ranges.syn)
the drop view propagates borrowing from the base.

## Steps and fixed-size groups

Starting in C++23, [`stride`](../lib/c++/include/__cf/range_stride)
visits the first element and advances by the specified positive step.
[`chunk`](../lib/c++/include/__cf/range_chunk) groups successive
elements, retaining the last group even when short. Both accept a
range and a width or a width alone for use in a pipe.

On a forward base, their [iterators](../lib/c++/include/__cf/range_step)
remember how much of the final step was unused. For five elements and
width three, the second position starts at index three. A reverse step
from the end moves back two elements. The [distance test](../tests/conformance/cases/library/view-stride-matrix.cpp)
checks all position pairs across complete and incomplete steps.
See the [stride iterator](https://timsong-cpp.github.io/cppwp/n4950/range.stride.iterator)
and [forward chunk iterator](https://timsong-cpp.github.io/cppwp/n4950/range.chunk.fwd.iter).

On an input-only base the two levels of a [chunk traversal](https://timsong-cpp.github.io/cppwp/n4950/range.chunk)
share one cursor. Advancing the outer iterator skips
[unread elements](../tests/conformance/cases/library/view-chunk-skip.cpp).
Consume the current group before taking the next. Only the forward
version can borrow from the underlying range. In C++26 both adaptors
can [round a reserve hint up](../tests/conformance/cases/library/view-chunk-hint.cpp)
without adding an exact size.

## Sliding windows

Starting in C++23, [`views::slide`](../lib/c++/include/__cf/range_slide)
advances one element at a time and yields only complete windows.
[Overlapping windows](../tests/conformance/cases/library/view-slide-overlap.cpp)
share the base elements. A width larger than the range produces no
windows.

The [three traversal strategies](https://timsong-cpp.github.io/cppwp/n4950/range.slide)
depend on the base. Sized random-access ranges locate the end directly.
Bidirectional common ranges cache the adjusted end. Other forward ranges
cache the trailing position of the first window. Later windows advance
both positions, comparing the trailing position with the base end.
[Copying a view](../tests/conformance/cases/library/view-slide-copy.cpp)
leaves its cache empty. In C++26 an approximate size gives an estimate of
the number of complete windows.

## Projecting and numbering elements

[`views::elements<N>`](../lib/c++/include/__cf/range_elements) selects
one member from each tuple. `keys` and `values` select members zero and
one. When the base produces references, assigning to a projected member
writes through to the original object. The [original C++20 iterator](https://timsong-cpp.github.io/cppwp/n4861/range.elements.iterator)
returns the result of `get` directly. In a range of temporary tuples this
can dangle. The [C++23 iterator](https://timsong-cpp.github.io/cppwp/n4950/range.elements.iterator)
materializes a [value member](../tests/conformance/cases/library/view-elements-temporary.cpp)
and still preserves a [reference member](../tests/conformance/cases/library/view-elements-reference.cpp).

[`views::enumerate`](../lib/c++/include/__cf/range_enumerate) pairs a
zero-based index with each element starting in C++23. The position travels
with the iterator. [Moving an element](../tests/conformance/cases/library/view-enumerate-move.cpp)
uses the underlying iterator's move customization. To get back the
original references, pipe the result through [`values`](../tests/conformance/cases/library/view-enumerate-values.cpp).

A common, sized base lets the end iterator carry the count. The
[C++26 end condition](https://timsong-cpp.github.io/cppwp/n5050/range.enumerate.view)
also requires forward traversal. The [single-pass test](../tests/conformance/cases/library/view-enumerate-common.cpp)
records which editions return a sentinel here.

## Splitting a range into fields

[`views::split`](../lib/c++/include/__cf/range_split) accepts a delimiter
element or a range of delimiters forming one pattern. Consecutive matches
produce empty fields. An empty pattern splits a nonempty input into
one-element fields.

* The [C++20 outer iterator](https://timsong-cpp.github.io/cppwp/n4861/range.split.outer)
  scans lazily, resumes at a mismatch and omits the empty field after a
  final delimiter. Single-pass input needs a statically known pattern
  size of zero or one.
* The [C++23 split view](https://timsong-cpp.github.io/cppwp/n4950/range.split.view)
  accepts forward ranges. It caches the first match and produces
  subranges of the underlying iterators, preserving contiguous access.
  [Copying a view](../tests/conformance/cases/library/view-split-cache.cpp)
  invalidates the cached match in the copy.
* [`views::lazy_split`](../lib/c++/include/__cf/range_lazy_split) provides
  lazy fields in C++23 and later. On input streams a field shares the
  cursor with the outer iterator. Advancing to the next field
  [skips any remaining elements](../tests/conformance/cases/library/view-lazy-split-input.cpp).

Both C++23 adaptors handle [overlapping candidates](../tests/conformance/cases/library/view-split-overlap.cpp)
and keep a [trailing empty field](../tests/conformance/cases/library/view-split-sentinel.cpp).
The [prefix tests](../tests/conformance/cases/library/view-split-matrix.cpp)
compare the positions and lengths of the fields with a separate index scan.
In [C++26](https://timsong-cpp.github.io/cppwp/n5050/range.lazy.split.view)
the const `begin()` member of `lazy_split_view` also requires a pattern
that supports forward traversal through a const object.

## Concatenating ranges in C++26

[`views::concat`](../lib/c++/include/__cf/range_concat) applies
`views::all` to a single argument. With several ranges, the iterator
stores one active position and identifies the segment by index. A new
segment starts only when the previous one is exhausted, which matters
when [reading an input stream](../tests/conformance/cases/library/view-concat-defer.cpp).

Moving backward requires a common end for every range except the last.
A [distinct final sentinel](../tests/conformance/cases/library/view-concat-unsized.cpp)
can coexist with random access. [Signed-distance tests](../tests/conformance/cases/library/view-concat-matrix.cpp)
check every ordered pair of positions including the end. Sizes and
approximate reserve hints are summed separately.

The [reference type](https://timsong-cpp.github.io/cppwp/n5050/range.concat.view)
is common to the input references. For example, concatenating `int` and
`long` arrays yields values. Two `int` arrays yield writable references.
[Iterator customizations](../tests/conformance/cases/library/view-concat-adl.cpp)
apply even across segment boundaries when the iterator types match.

## Input streams

[`views::istream<T>`](../lib/c++/include/__cf/range_istream) accepts an
lvalue input stream. Include the stream header that defines extraction for
`T`. Calling `begin()` reads a value, as does advancing the move-only
iterator. The view owns [one shared value](../tests/conformance/cases/library/view-istream-wide.cpp).
A successful extraction that sets only `eofbit` still yields the last value.
The sentinel compares equal after extraction fails. Keep the stream and
the view alive for the whole traversal.

C++20 follows [N4861](https://timsong-cpp.github.io/cppwp/n4861/range.istream.view)
for default construction. A view without a stream produces an empty range.
From C++23 the view requires a stream and its iterator no longer needs a
default constructor, following [P2325R3](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2021/p2325r3.html).

In C++23, [a pipeline](../tests/conformance/cases/library/view-istream-pipeline.cpp)
can collect selected values directly in a vector. A [range formatter](../tests/conformance/cases/library/format-range-stream.cpp)
can also consume the stream in one pass.

## Single-pass views in C++26

[`views::as_input`](../lib/c++/include/__cf/range_input) wraps a stronger iterator into a move-only input iterator, inheriting the underlying sentinel and borrowing properties. Inputs that are already non-common single-pass ranges directly use `views::all`. Tests verify [const filter views](../tests/conformance/cases/library/view-as-input-const-filter.cpp), [move and swap](../tests/conformance/cases/library/view-as-input-indirect.cpp), and sentinel distance.

[`views::cache_latest`](../lib/c++/include/__cf/range_cache) allows the predicate and loop body to repeatedly read the computed result at the current position. When the underlying iterator returns a reference, the address is cached; when it returns a pure rvalue, the object is constructed directly in the cache, making it applicable to [non-movable values](../tests/conformance/cases/library/view-cache-latest-immovable.cpp). Incrementing the iterator first destroys the cached value. Copying and moving the view do not transfer the cached value. If [evaluation throws an exception](../tests/conformance/cases/library/view-cache-latest-retry.cpp), the next dereference can retry. `iter_move` and `iter_swap` still operate directly on the underlying iterator.

## Re-test

~~~sh
make conformance TEST_FLAGS='--strict --filter "/view-(istream|filter|transform|as-input|cache-latest|while|take-while|drop-while|stride|chunk|slide|elements|enumerate|split|lazy-split|concat)-|/ranges-to-"'
~~~

The `cf-test` marker for each test case lists the applicable version, clause, and expected result. External implementation comparisons additionally include `--reference g++`, and configurations where version macros or library feature macros have not yet reached the target value are reported as skipped. The individual tests constrain only specific observable behaviors and do not yet exhaustively constrain degradation, iterator combinations, exception paths, or complexity upper bounds.
