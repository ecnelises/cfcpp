# Sequential containers

## Deque

[`std::deque`](../lib/c++/include/deque) stores elements in blocks indexed by a circular table, where both the block width and table length are powers of two. The unsigned coordinate of the first element can wrap around from zero, and indices are decomposed into a block number and an offset within the block. Table growth only transfers block pointers, preserving references to elements. Inserting a single element at either end constructs only one `T`. The table occasionally requires allocating and copying multiple pointers, resulting in an amortized constant amount of machine work for endpoint operations. Middle insertions buffer the input, grow at the nearer end, and rotate the adjacent interval. Middle deletions move elements toward the nearer end, with the number of assignments not exceeding the smaller of the counts of elements retained on either side.

[Iterators](../lib/c++/include/__cf/deque_iterator) hold the chunk table and coordinates. After swapping containers, they still follow the original elements. When the first element is deleted and the last element is not removed, the original past-the-end iterator remains valid. `operator[]`, popping from an empty queue, and erasing positions check preconditions on the VM. Accessing destroyed elements triggers lifetime checks. Since an invalidation generation has not yet been recorded for each iterator, it is not guaranteed that all uses of invalidated iterators will be caught.

Use `allocator_traits` to obtain the element and table storage, rebinding the table's allocator during construction. If the construction of a single endpoint element fails, the uncommitted table and new block are discarded. This covers propagation, non-propagation, moves to unequal allocators, and `pmr::deque`. Complex custom pointers, all exception combinations for multi-element operations, and implementation limits still require verification. C++23 enables `from_range` and range modification, while C++26 constant evaluation covers allocation, insertion, deletion, shrinkage, and deallocation.

## Re-test

~~~sh
python3 tests/run.py build/bin Source.test_segmented_deque
make conformance TEST_FLAGS='--filter "/deque-" --strict'
~~~

[Model testing](../tests/programs/segmented_deque.cpp) uses seed 5050 with a fixed-length array as an independent reference. Each optimization level runs for 24,576 steps, comparing size, bounds, and sampled positions step by step, with full comparisons of order and reverse indices every 31 steps and at the final step. The tests also verify the return values of insertions, element addresses, swaps, and iterators saved before endpoint deletions. Clause tests additionally cover [endpoint construction failure](../tests/conformance/cases/library/deque-end-throw.cpp), [allocation failure](../tests/conformance/cases/library/deque-allocation-failure.cpp), and [deletion complexity](../tests/conformance/cases/library/deque-erase-count.cpp).
