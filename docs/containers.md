# Containers

## Packed vector range insertion

The [packed specialization](../lib/c++/include/__cf/vector_bool) uses
available bits before growing during `append_range`. When the input
exceeds capacity, it copies the filled words into temporary storage
using the same allocator and commits only after consuming the range.
A [throwing conversion](../tests/conformance/cases/library/vector-bool-append-rollback.cpp)
restores the old size, clears unused tail bits and leaves existing
proxies in the original allocation. A high C++26 reserve hint alone
does not trigger growth. This check covers appending, including a
non-common range. Middle insertion follows a separate path.

## Deque

[`std::deque`](../lib/c++/include/deque) stores elements in blocks indexed by a circular table, where both the block width and table length are powers of two. The unsigned coordinate of the first element can wrap around from zero, and indices are decomposed into a block number and an offset within the block. Table growth only transfers block pointers, preserving references to elements. Inserting a single element at either end constructs only one `T`. The table occasionally requires allocating and copying multiple pointers, resulting in an amortized constant amount of machine work for endpoint operations. Middle insertions buffer the input, grow at the nearer end, and rotate the adjacent interval. Middle deletions move elements toward the nearer end, with the number of assignments not exceeding the smaller of the counts of elements retained on either side.

[Iterators](../lib/c++/include/__cf/deque_iterator) hold the chunk table and coordinates. After swapping containers, they still follow the original elements. When the first element is deleted and the last element is not removed, the original past-the-end iterator remains valid. `operator[]`, popping from an empty queue, and erasing positions check preconditions on the VM. Accessing destroyed elements triggers lifetime checks. Since an invalidation generation has not yet been recorded for each iterator, it is not guaranteed that all uses of invalidated iterators will be caught.

Use `allocator_traits` to obtain the element and table storage, rebinding the table's allocator during construction. If the construction of a single endpoint element fails, the uncommitted table and new block are discarded. This covers propagation, non-propagation, moves to unequal allocators, and `pmr::deque`. Complex custom pointers, all exception combinations for multi-element operations, and implementation limits still require verification. C++23 enables `from_range` and range modification, while C++26 constant evaluation covers allocation, insertion, deletion, shrinkage, and deallocation.

For batches that grow either end, the deque retains its original block
table until the last construction succeeds. If conversion, input
traversal or allocation fails during growth, it releases the new
elements and blocks, then restores the saved table. This keeps old
iterators usable even after [multiple reallocations](../tests/conformance/cases/library/deque-range-rollback.cpp).
The tests cover [allocation failure](../tests/conformance/cases/library/deque-allocation-failure.cpp)
on both sides and [constant evaluation](../tests/conformance/cases/library/deque-constexpr-rollback.cpp).
The rollback ends before rotating a middle insertion. No additional
guarantee is assumed for throwing move assignments during rotation.

## Hive

[C++26 `hive`](../lib/c++/include/hive) stores elements in separately
allocated blocks. Insertion, erasure and reservation preserve pointers and
iterators to existing elements. Insertion ignores the hint. An empty block
becomes reserved and can serve a later insertion. The implementation keeps
three lists for active blocks, partially filled active blocks and reserved
blocks. [Iterators](../lib/c++/include/__cf/hive_block) store the block and
slot. Each active block has an order number for comparisons across blocks.
Moving a block to another hive preserves the identity of its iterators.

A block records one occupancy bit per slot. Two 64-bit summaries identify
words with live elements and words with free slots. A search across a long
run of holes skips empty words. Up to 64 slots use the inline bitmap.
Larger blocks use extra storage from the rebound allocator. The normal
hard and default limits are 1 through 4,096 slots. A smaller allocator
maximum reduces the hard limit when available at compile time. Without
reservation, a new block starts at eight slots and subsequent blocks use
the current total capacity, subject to the block limits and remaining
space. Invalid block limits throw `length_error`. Self-splice has no effect.

[Reserve and trim](../lib/c++/include/__cf/hive_capacity) leave active blocks
in place. Trimming with a lower bound stops when releasing another reserved
block would take capacity below that bound. Reshaping moves the elements
from blocks outside the requested range and releases incompatible storage.
Shrinking can repack all elements. Splice checks block sizes before moving
any links and leaves the source's reserved blocks in place. Sorting uses
an index permutation and temporary storage from the allocator.

[Model tests](../tests/programs/hive_edits.cpp) keep a separate table of
owners, addresses and saved iterators through 32,768 modifications. They
also erase the interior of two full 4,096-slot blocks, refill the holes and
verify the sorted result. The [allocation failure test](../tests/conformance/cases/library/hive-allocation.cpp)
exercises all three allocations on the large-block path. The VM can reject
a dereference of a vacant slot. It cannot generally distinguish an old
iterator from a new one once a slot is reused.

## Queues, Stacks, and Priority Queues

[`<queue>`](../lib/c++/include/queue) and [`<stack>`](../lib/c++/include/stack) share the construction, allocator, and comparison logic of the [sequence container adapter](../lib/c++/include/__cf/sequence_adaptor). Queues pop from the front, while stacks pop from the back. `emplace` preserves the container's return type, such as the proxy reference](../tests/conformance/cases/library/adaptor-stack-proxy.cpp) of [`vector<bool>`. The [priority queue](../lib/c++/include/__cf/priority_queue) builds a heap based on the comparator and adjusts along the heap path when inserting or deleting a single element. Swapping exchanges both the comparator and the underlying container.

As specified by [N4861](https://timsong-cpp.github.io/cppwp/n4861/priqueue.cons), the C++20 priority queue iterator constructors append to the supplied or default container. Starting in C++23, constructors that take only iterators and a comparator construct the container directly from the iterator pair. `push_range` uses `append_range` when available and falls back to inserting one element at a time. Iterator pair constructors for `queue` and `stack` and range constructors for all three adaptors are available from C++23. C++26 supports constant evaluation. Formatting specializations and complete feature-test macro coverage across the adaptors still need work.

The [`priority_queue` deduction guides](https://timsong-cpp.github.io/cppwp/n4950/priqueue.overview) include three-, four-, and five-argument forms that start with an iterator pair and end with an allocator. libstdc++ 14 supports the allocator-taking constructors when the type is explicit, but lacks these deduction guides. The tests cover the [allocator alone](../tests/conformance/cases/library/adaptor-heap-pair-allocator.cpp), [comparator and allocator](../tests/conformance/cases/library/adaptor-heap-pair-compare-allocator.cpp), [copied container](../tests/conformance/cases/library/adaptor-heap-copy-combined.cpp), and [moved container](../tests/conformance/cases/library/adaptor-heap-move-combined.cpp). All four programs return 42 with Clang 19 and libc++ 19 in C++23 mode at both `-O0` and `-O2`. The report retains the GCC differences.

## Linked list

[`<list>`](../lib/c++/include/list) uses a sentinel-based doubly linked circular list to record the head, tail, and element count, while [`<forward_list>`](../lib/c++/include/forward_list) retains only forward links. In the latter, `before_begin()` points to the list head, and `end()` is a null pointer. Both share [for node management and operations](../lib/c++/include/__cf/list_chain), while externally preserving [their respective insertion positions, return values, and range rules](../lib/c++/include/__cf/linked_sequence). The C++20 clause name is [`forwardlist.ops`](https://timsong-cpp.github.io/cppwp/n4861/forwardlist.ops), and subsequent drafts adopt [`forward.list.ops`](https://timsong-cpp.github.io/cppwp/n4950/forward.list.ops).

Node allocation uses a rebinding allocator, and elements are constructed and destroyed via `allocator_traits`. Batch insertion first builds a temporary chain, then splices it into the target sequence only after all operations succeed. [The third copy throws](../tests/conformance/cases/library/list-insert-exception.cpp) and [allocation interruption](../tests/conformance/cases/library/forward-list-allocation-exception.cpp) verifies the rollback path. `remove` Retains detached nodes until the comparison ends, allowing values to be deleted [references to elements within the container](../tests/conformance/cases/library/list-remove-alias.cpp).

Stable merge sort begins with ordered segments of length 1, doubling the segment length in each round. At most one node is moved after each successful comparison. If the comparator throws an exception, existing links remain traversable. Merge and splice operations do not reconstruct elements. The VM checks the current list ownership at modification sites and marks additional sentinels to distinguish `--end()` from [`--begin()`](../tests/conformance/cases/vm/list-prev-begin.cpp). These extra checks increase the VM's traversal cost. Native targets do not perform per-iteration scans. All combinations of custom pointers and allocators, as well as all invalidated iterators, remain unexhausted.

## Ordered associative containers

[`<set>`](../lib/c++/include/set) and [`<map>`](../lib/c++/include/map) jointly provide `set`, `multiset`, `map`, and `multimap`. All four are implemented on the same [red-black tree](../lib/c++/include/__cf/rb_tree). The header node stores the root, the minimum node, and the maximum node. When deleting an element with two children, the successor node is moved to its position, preserving the successor's object address. The red-black tree restores balance based on parent nodes and colors.

[Find and insert](../lib/c++/include/__cf/ordered_tree)determine key equivalence based on the comparator. When duplicate keys are allowed, ordinary insertion appends to the end of the equivalent range, while hinted insertion selects a position as close as possible to before the hint. Supports transparent comparator lookup, C++23 heterogeneous erase and extract, and C++26 heterogeneous insert and access. [Find test](../tests/conformance/cases/library/ordered-lookup-equivalent.cpp)uses a different equivalence relation than `==`, [heterogeneous insertion test](../tests/conformance/cases/library/ordered-transparent-map-try.cpp)checks the number of key constructions.

[Node handles](../lib/c++/include/__cf/associative_node)manage detached objects and their corresponding allocators. In case of a conflict in the target, a regular insertion places the node into the return result, while a hint insertion leaves the node with the original handle. `merge` Directly transfers the node, handling duplicate keys according to the target's uniqueness policy. `extract` Invalidates old iterators. The VM records the generation of the extracted node to check old iterators after [reinsertion](../tests/conformance/cases/vm/ordered-generation-dereference.cpp), while also allowing the use of original iterators after [merging](../tests/conformance/cases/library/ordered-generation-merged.cpp). The VM checks the owning container of the modified position via parent links, whereas native targets do not retain these two checks. All rules regarding raw pointers or references spanning node handle ownership changes remain untracked.

N5050 added constant evaluation support for ordered containers. [Erased map nodes](../tests/conformance/cases/library/ordered-node-map-constexpr.cpp) can access `mapped()`. Their [`key()`](https://timsong-cpp.github.io/cppwp/n5050/container.node.observers) are not `constexpr` declared in that draft, and checking [constant expression diagnostics](../tests/conformance/cases/diagnostics/ordered-node-key-constant.cpp). All combinations of custom pointers, allocators, and comparators that throw exceptions still require checking.

## Flat associative containers

[<flat_set>](../lib/c++/include/flat_set) and
[<flat_map>](../lib/c++/include/flat_map) provide the four C++23 adaptors.
A set holds one sequence. A map keeps keys and mapped objects in separate
sequences and exposes a pair of references through each
[iterator](../lib/c++/include/__cf/flat_iterator). Key references are always
const. The iterator models random access and advertises the legacy input
category because dereferencing it produces a proxy. When an underlying
sequence reallocates or shifts elements, iterators and references into that
sequence can become invalid.

[Lookup](../lib/c++/include/__cf/flat_support) uses binary search on keys.
An insertion hint inside an equivalent group identifies the desired gap.
Without a hint, a new equivalent element follows that group. Bulk insertion
stably sorts offsets into the incoming suffix and merges them with offsets
into the original prefix. A cycle permutation applies the resulting order
to both columns. Already ordered appends skip the permutation. The unique
variants keep the first element of each equivalent group. For a sorted tag,
the caller supplies ordered input and, for a unique adaptor, distinct keys.
The implementation checks matching column lengths during construction and
replacement. A failed mutation may empty an adaptor to restore its invariants.

The [C++23 modifiers](https://timsong-cpp.github.io/cppwp/n4950/flat.map.modifiers)
include heterogeneous insertion for transparent comparison objects.
C++26 adds constant evaluation and sorted forms of `insert_range`.
[Allocator construction](../tests/conformance/cases/library/flat-allocator-resource.cpp)
uses an allocator for each sequence, with separate rebinds for range
deduction. Tests cover vectors, deques and polymorphic resources. Throwing
custom sequence types, unusual proxy references and stateful allocator
propagation need further testing.

[The flat container model](../tests/programs/flat_containers.cpp) shares an
independent [sorted array](../tests/programs/ordered_model.hpp) with the
node-based container tests. At each optimization level it checks 32,768
edits, including hinted and bulk insertion, range erasure, filtering, storage
transfer and updates through an iterator. It also counts comparisons during
ordered appends, a sorted merge and 4,096 searches.

## Unordered associative containers

[`<unordered_set>`](../lib/c++/include/unordered_set) and [`<unordered_map>`](../lib/c++/include/unordered_map) provide set, map, and two versions that allow equivalent keys. They share the implementation of [node ownership](../lib/c++/include/__cf/associative_node), [insertion and deletion](../lib/c++/include/__cf/associative_modifiers), and [map access](../lib/c++/include/__cf/associative_access) with ordered containers.

[Hash table](../lib/c++/include/__cf/hash_table)places elements of the same bucket in a contiguous interval of the global chain, where empty buckets do not affect iteration. Equivalent keys within a bucket form a contiguous group, with the head and tail of the group recording each other's positions. During re-bucketing, new buckets are allocated first, and links are rearranged using cached hash values to preserve element addresses and the internal order of equivalent groups. [Collision test](../tests/conformance/cases/library/unordered-policy-collision-order.cpp)maps all keys to the same bucket. When transferring nodes across containers, the destination uses its own hash function and equality predicate.

The VM iterates over invalidated node iterators to extract, re-bucket, and merge, but it still cannot check all uses of raw references, tail iterators, or custom pointers. Extreme values of the floating-point load factor and exception safety still require broader validation. The C++26 [constant evaluation test](../tests/conformance/cases/library/unordered-policy-constant.cpp) uses a user-provided `constexpr` hash function.

## Re-test

~~~sh
python3 tests/run.py build/bin Source.test_segmented_deque Source.test_hive_edits Source.test_container_adaptors Source.test_linked_sequences
python3 tests/run.py build/bin Source.test_hash_invariants Source.test_red_black_invariants Source.test_ordered_sequences Source.test_ordered_complexity Source.test_flat_containers
make conformance TEST_FLAGS='--filter "/deque-|/hive-|/flat-|/ordered-|/unordered-|/adaptor-|/(forward-)?list-" --strict'
~~~

[Model testing](../tests/programs/segmented_deque.cpp) uses seed 5050 with a fixed-length array as an independent reference. Each optimization level runs for 24,576 steps, comparing size, bounds, and sampled positions step by step, with full comparisons of order and reverse indices every 31 steps and at the final step. The tests also verify the return values of insertions, element addresses, swaps, and iterators saved before endpoint deletions. Clause tests additionally cover [endpoint construction failure](../tests/conformance/cases/library/deque-end-throw.cpp), [allocation failure](../tests/conformance/cases/library/deque-allocation-failure.cpp), and [deletion complexity](../tests/conformance/cases/library/deque-erase-count.cpp).

[Adapter model test](../tests/programs/container_adaptors.cpp) Using seed 4861, 16,384 operations were executed. At each step, the expected first-in-first-out and last-in-first-out orders are maintained independently using arrays, the maximum and minimum values are found via a frequency table, and every pair of parent and child elements is checked within the heap.

[Linked list model test](../tests/programs/linked_sequences.cpp) Using seed 4950, perform 8,192 edits for each of the two linked lists. Independent arrays store insertion indices, keys, addresses, and iterators. Verify element order, iterator ownership, live counts, and reverse traversal of doubly linked lists step by step. Elements are non-copyable and non-movable.

[Red-black tree tests](../tests/programs/rb_invariants.cpp) Exhaust all insertion and deletion orders for five distinct keys, totaling 14,400 pairs, followed by 65,536 random modifications. At each step, verify parent links, colors, black heights, minimum values, maximum values, ordering, and node counts. [Public interface tests](../tests/programs/ordered_sequences.cpp) Maintain keys and insertion sequences using an independent sorted array, executing 8,192 steps for each of the four containers. Ensure that traversal, boundaries, the relative order of equivalent keys, and deletion return values all match.

[Comparison count test](../tests/programs/ordered_complexity.cpp)Establish reproducible regression thresholds for this implementation, checking sorted input, correct hints, and lookup. The thresholds are chosen by the implementation. The standard asymptotic complexity requirements are in [`associative.reqmts`](https://timsong-cpp.github.io/cppwp/n5050/associative.reqmts), and these constants cannot be used to determine whether another implementation conforms to the standard.

[Hash chain test](../tests/programs/hash_invariants.cpp)Performs 65,536 modifications using 19 keys and 7 hash values. Each step checks bucket boundaries, links, total node count, group endpoints, and insertion order.
