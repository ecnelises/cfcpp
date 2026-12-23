# Polymorphic Memory Resources

`<memory_resource>` is available starting from C++20 `std::pmr::memory_resource`, `polymorphic_allocator`, default resource control, monotonic buffers, and two memory pools. `std::pmr::vector` and `std::pmr::generator` starting from C++23 use this allocation interface.

## Alignment and Storage Strategies

- `std::align` updates the pointer and remaining capacity only when the entire request can be accommodated. `std::assume_aligned` requires the template argument to be a power of two. C++26 also allows checking addresses using `std::is_sufficiently_aligned`.
- [Monotonic buffer](../lib/c++/include/__cf/monotonic_buffer)prefers the space provided by the caller. If no initial buffer or size hint is given, the capacity target for the first block is 1024 bytes. After each upstream request, the capacity target for the next block doubles, and growth stops when the size limit is reached. Individual deallocation does not reclaim space. `release()` Returns all upstream blocks and restores the state from construction.
- [Memory pools](../lib/c++/include/__cf/pool_resource)partition block sizes into powers of two ranging from 8 to 4096 bytes. Each expansion starts with a maximum of 4 blocks and grows by a factor of two. `max_blocks_per_chunk` The upper limit is 64, and `largest_required_pool_block` the upper limit is 4096. Zero options take the corresponding upper limit, and block sizes are rounded up. Requests exceeding the threshold or requiring alignment greater than 4096 bytes use separate upstream allocations. Control information is located after the payload. Synchronous pools use `atomic_flag` to serialize allocation, deallocation, and batch reclamation.
- The default resource pointer is updated using atomic exchange, and the lifetime of the resource object is managed by the caller. The copy constructor of `polymorphic_allocator` retains the resource, and the `select_on_container_copy_construction` selected during container copying is the default resource at that time.

[checks the virtual machine](../src/ir/vm_resource.cpp) by attaching identity, byte ranges, and upstream allocation records to each allocation. Upon deallocation, it verifies the requested address, size, alignment, and the equality of checkable resources. Even if the same pool returns the same address again, old pointers cannot be used to access the new allocation. Releasing an upstream allocation also invalidates its downstream pointers. Custom allocations that directly bypass `memory_resource` and all cross-thread behaviors remain outside the scope of these checks.

## Nested containers

The `scoped_allocator_adaptor` of [`<scoped_allocator>`](../lib/c++/include/scoped_allocator) requests storage from the outer scope via `allocator_traits`. When constructing elements, `uses_allocator_construction_args` inserts the next level allocator based on the element type, including the case of constructing the two members of `pair` separately. The innermost allocator returns itself in deeper nesting.

[The two-layer vector test case](../tests/conformance/cases/library/scoped-allocator-vector-copy.cpp) assigns an independent identifier to each layer and invokes `select_on_container_copy_construction` separately during copying. The test case verifies the identifiers observed by the new outer layer and the new elements to prevent copying only the outermost state. Storage management, custom construction and destruction hooks, type rebinding, and comparison have separate test cases.

## Verification

~~~sh
python3 tests/conformance/run.py --filter 'pmr-|memory-align-|generator-alloc-|scoped-allocator-' --strict
python3 tests/run.py build/bin -k synchronized_pool
~~~

[The eight-thread stress test](../tests/programs/pool_threads.cpp)relies on the Linux pthread interface and is executed locally with both `-O0` and `-O2`. Each run performs 32768 pairs of allocations and deallocations while alternately setting the default resource. The VM only verifies the single-threaded execution path. Cross-target CPU emulation tests also do not prove the correctness of system thread synchronization.

The default resource allocation invokes the replaceable global `operator new` and the size-aware `operator delete`. When the default alignment is exceeded, the same `std::align_val_t` is passed to both. Upon allocation failure, the default implementation reads the current `new_handler`, and retries after the handler returns normally. Thread isolation for oversized allocations, natively over-aligned class objects, and exceptional states remains to be refined.
