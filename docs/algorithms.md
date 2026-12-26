# Algorithms and Verification

[`<algorithm>`](../lib/c++/include/algorithm) provides both classic iterator functions and `std::ranges` algorithm objects. Range overloads use `begin` and `end` to obtain boundaries and can accept sentinels that differ from iterators. When two inputs are involved, the return value determines the borrowing relationship for each range separately. `__cf/algorithm_result` centrally defines returned records, member conversions, and aliases.

| Implementation | Conventions and Overrides |
| --- | --- |
| [matches](../lib/c++/include/__cf/algorithm_match) | Empty patterns, head and tail, repeated matching, and independent projections on both sides. C++23's prefix and suffix, `contains_subrange` and `find_last` series are released in separate versions. |
| [writes to](../lib/c++/include/__cf/algorithm_write) | Handles single-pass input, write-only output, in-place transformation, and proxy references. Range moves use `ranges::iter_move`, and swaps use `ranges::iter_swap`. |
| [Sequential transformation](../lib/c++/include/__cf/algorithm_order) | Rotate, permute, and shift. When only forward iteration is supported, right shifts use the prefix as a circular buffer. |
| [Binary search](../lib/c++/include/__cf/algorithm_bounds)and[extrema](../lib/c++/include/__cf/algorithm_min) | Supports heterogeneous comparisons, processes pairs `minmax_element`, and retains the first minimum and the last maximum. |
| [Heap](../lib/c++/include/__cf/algorithm_heap) and [Order Statistics](../lib/c++/include/__cf/algorithm_select) | Heap sort, partial sort, and copy. `nth_element` Selects the pivot using the median of medians of groups, performs a three-way partition to exclude equal elements in a single pass, and avoids copying the pivot. |
| [Stable sort and merge](../lib/c++/include/__cf/algorithm_stable)and[partition](../lib/c++/include/__cf/algorithm_partition) | The temporary buffer is constructed element by element and destroyed in reverse order; when memory allocation fails, divide-and-conquer and in-place rotation are employed; merging uses distinct binary search boundaries to preserve the original order of equivalent elements. |
| [Ordered set](../lib/c++/include/__cf/algorithm_set) | Merge, inclusion determination, intersection, union, difference, and symmetric difference. Test to verify the count and source of duplicate keys. |
| [Random operations](../lib/c++/include/__cf/algorithm_random) | Fisher–Yates shuffling, stable forward sampling, single-pass reservoir sampling and C++26 bulk generation |
| [C++23 Folding](../lib/c++/include/__cf/algorithm_fold) | Overloads for left folding, right folding, taking the first or last element as the initial value, and those with input iterators for the result. Empty ranges, changes in initial value type, and C++26 list initialization each have independent tests. |

## Execution policies

In all three editions the [classic algorithms](../lib/c++/include/__cf/algorithm_policy)
and [numeric algorithms](../lib/c++/include/__cf/numeric_policy) accept
standard execution policies. The implementation runs them sequentially
on the calling thread, including `par`, `unseq` and `par_unseq`.
An exception escaping an element operation terminates execution.
The [policy overload of adjacent_difference](../tests/conformance/cases/library/policy-numeric.cpp)
reads adjacent input elements directly and requires disjoint output.

The [C++26 range overloads](../lib/c++/include/__cf/algorithm_execution)
use sized random-access ranges or iterators with sized sentinels.
Overloads with a bounded output stop at the destination limit.
An empty comparator argument can select the default comparison
while a pointer to a member selects the projection.

```cpp
#include <algorithm>
#include <execution>

struct Row { int key; };
int main() {
  Row rows[]{{42}, {21}};
  std::ranges::sort(std::execution::par, rows, {}, &Row::key);
  return rows[1].key;
}
```

Run `make conformance TEST_FLAGS='--strict --filter "/policy-"'`
to check policy overload selection, projections, result positions,
exception handling and edition boundaries.

## Uninitialized storage

The [iterator algorithms](../lib/c++/include/__cf/raw_algorithms) and
[range algorithms](../lib/c++/include/__cf/raw_ranges) share the
[construction loops](../lib/c++/include/__cf/raw_storage). They support
default and value initialization, filling, copying, moving and
destruction. Default initialization of a scalar can leave its value
indeterminate. Value initialization zeroes it.

In a transfer the destination iterator marks the end of the initialized
prefix. It advances before the source iterator. If reading or advancing
the input throws, the handler destroys the entire prefix. The ranges
overloads stop at either bound, use `ranges::iter_move` for moves and
compute the borrowing of the input and output independently. A move
that throws may already have modified some of the source elements.

The [C++26 overloads](https://timsong-cpp.github.io/cppwp/n5050/memory.syn)
support constant evaluation and list initialization of the fill value.
Execution policies use an ordered traversal with no temporary storage.
The ranges policy overloads require sized random-access inputs and
destinations. An exception escaping an element operation under a
standard policy invokes `terminate`.

The [rollback test](../tests/programs/raw_storage.cpp) repeatedly uses
one allocation of 128 elements. It injects a failure at every position
for ten operations, then runs each to completion. It checks object
identity, initialization, and exactly one destruction per constructed
object. Run `python3 tests/run.py build/bin Source.test_raw_storage`
for the C++20 and C++26 native checks at both optimization levels.

## How to retest

Run these commands from the project root. The first runs bounded exhaustive checks and exercises failure paths in replaceable allocation functions. The second checks individual clauses, covering compile-time results, runtime values, return types, projections, dangling prevention, and language edition constraints.

```sh
python3 tests/run.py build/bin Source.test_range_sequences Source.test_order_statistics Source.test_searchers Source.test_replacement_allocation_policy
make conformance TEST_FLAGS='--strict --filter "library/(ranges-(alg|match|fold|write|order|bounds|extrema|stable|set|partition|selection)|algorithm-classic)-"'
```

When comparing, retain the combination of compiler and standard library. GCC 14 with libstdc++ did not invoke the iterator's `iter_move` in [custom move](../tests/conformance/cases/library/ranges-alg-move-adl.cpp), allowing the result of the right-hand container to retain the iterator type in [the borrowed state of the two inputs](../tests/conformance/cases/library/ranges-match-mismatch-borrow.cpp). Clang 19 with libc++ passed both test cases. The criteria are found in [N4950's move algorithms](https://timsong-cpp.github.io/cppwp/n4950/alg.move) and [mismatch](https://timsong-cpp.github.io/cppwp/n4950/mismatch). The custom move test returns the same value as dereferencing and additionally records the number of invocations.

These results cover the listed combinations. Additional iterator and
constraint cases, complexity bounds and exception paths still need
independent checks. The policy tests make no timing or concurrency claim.

## Sampling and generation

Both shuffle interfaces draw one uniform index from the remaining prefix
for each swap. Sampling a forward range counts the elements first, then
selects a stable subsequence. For a single-pass source, the output must
support random access so that a later selection can replace an earlier
one. Both paths use the [same rejection sampler](../lib/c++/include/__cf/random_bits)
as the integer distribution.

C++26 `ranges::generate_random` calls an available bulk member on the
generator or distribution. Otherwise it fills the range one element at a
time. The generator and distribution retain their state across calls.
Run `make conformance TEST_FLAGS='--strict --filter "/random-(sample|reservoir|shuffle|generate)"'`
to check these paths.
