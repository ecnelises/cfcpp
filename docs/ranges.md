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

[N4950](https://timsong-cpp.github.io/cppwp/n4950/range.utility.conv) specifies the incremental addition path using `back_inserter` or `inserter`. [N5050](https://timsong-cpp.github.io/cppwp/n5050/range.utility.conv) selects in the order of `emplace_back`, `push_back`, `emplace`, and `insert`, allowing space to be reserved with `reserve_hint`. The tests separately check the priority of each candidate, hints without exact length, the destruction of](../tests/conformance/cases/library/ranges-to-cleanup.cpp) when [throws an exception, and single-pass coroutine input.

## Single-pass views in C++26

[`views::as_input`](../lib/c++/include/__cf/range_input) wraps a stronger iterator into a move-only input iterator, inheriting the underlying sentinel and borrowing properties. Inputs that are already non-common single-pass ranges directly use `views::all`. Tests verify [const filter views](../tests/conformance/cases/library/view-as-input-const-filter.cpp), [move and swap](../tests/conformance/cases/library/view-as-input-indirect.cpp), and sentinel distance.

[`views::cache_latest`](../lib/c++/include/__cf/range_cache) allows the predicate and loop body to repeatedly read the computed result at the current position. When the underlying iterator returns a reference, the address is cached; when it returns a pure rvalue, the object is constructed directly in the cache, making it applicable to [non-movable values](../tests/conformance/cases/library/view-cache-latest-immovable.cpp). Incrementing the iterator first destroys the cached value. Copying and moving the view do not transfer the cached value. If [evaluation throws an exception](../tests/conformance/cases/library/view-cache-latest-retry.cpp), the next dereference can retry. `iter_move` and `iter_swap` still operate directly on the underlying iterator.

## Re-test

~~~sh
make conformance TEST_FLAGS='--strict --filter "/view-(filter|transform|as-input|cache-latest)-|/ranges-to-"'
~~~

The `cf-test` marker for each test case lists the applicable version, clause, and expected result. External implementation comparisons additionally include `--reference g++`, and configurations where version macros or library feature macros have not yet reached the target value are reported as skipped. The individual tests constrain only specific observable behaviors and do not yet exhaustively constrain degradation, iterator combinations, exception paths, or complexity upper bounds.
