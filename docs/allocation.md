# Allocation functions and object lifetime

## Declarations and Selection

[The frontend](../src/front/storage.cpp) establishes 12 global implicit declarations according to [basic.stc.dynamic](https://timsong-cpp.github.io/cppwp/n5050/basic.stc.dynamic.general). Basic types and aligned enumerations may appear in function signatures, but users still require the corresponding declarations to look up standard library type names. If the source file does not include `<new>` and the generated code utilizes implicit declarations, the compiler compiles the [target library](../lib/c++/include/new) in an independent context and merges the required weak definitions. The user's header file search paths and macros do not modify this context. Replacement definitions provided by the program take precedence.

`new` The expression first looks up class members, and the leading `::` can specify a global lookup. Allocation overload resolution uses the requested number of bytes, the required alignment value, and the placement arguments. Only if no match is found does it change whether the alignment value is passed and retry. Ordinary deallocation prefers destroying delete, then considers alignment, with in-class selection preferring the version without a size parameter. Global ordinary deallocation prefers the version with a size parameter for complete single objects or arrays requiring destruction.

The `new` node of the semantic tree retains the number of elements, duplicate initializers, storage address or allocation call, and the explicitly written initializers for each element. `callee` denotes the deallocation function to be called upon initialization failure. You can examine the representation of the side-effectful argument](../tests/conformance/cases/language/class-new-placement.cpp) in [within the semantic tree and CFIR.

~~~sh
src=tests/conformance/cases/language/class-new-placement.cpp
build/bin/cfcpp --emit-ast --pretty "$src"
build/bin/cfcpp-fe --target=vm "$src" | build/bin/cfcpp-opt -O2 - | build/bin/cfcpp-vm --json -
~~~

## Initialization, Exceptions, and Release

- If a non-throwing allocation function returns a null pointer, initialization is skipped. Allocation is still performed when the number of array elements is zero. Constant evaluation omits calls to replaceable global allocation functions and requires that dynamic storage be deallocated before the evaluation is complete.
- [Initialization rollback](../src/front/allocation.cpp)saves the transformed placement arguments. If the constructor throws an exception, the compiler destructs the completed array prefix in reverse order and calls the matching deallocation function with the original arguments. If no unique matching placement delete is found, exception propagation continues directly.
- Native targets use a 16-byte prefix for arrays with non-trivial destructors or for arrays that require passing the size to a class deallocation function. The non-allocating placement array forms in the standard library do not use a prefix. The VM stores the length in the object record.
- Virtual destruction obtains the complete object address and size from the [dynamic dispatch table](../src/front/dispatch.cpp). The destroying delete of the dynamic type takes over destruction. Explicit global deallocation still dispatches destruction dynamically and bypasses class-specific deallocation.
- `std::allocator` requests global scalar allocation at runtime. Constant evaluation and the VM distinguish between acquired storage, active elements, and ended lifetimes. The default polymorphic allocation path is described in [memory resources](memory-resources.md).

## C++26 value wrappers

[`indirect`](../lib/c++/include/__cf/indirect) constructs the allocator
before allocating its object. With unequal non-propagating allocators
assignment constructs a replacement before releasing the old allocation.
Comparisons support types with only `operator<`. A valueless wrapper
hashes to zero in this implementation.

[`polymorphic`](../lib/c++/include/__cf/polymorphic) rebinds the allocator
for node storage. The original allocator constructs and destroys the
actual derived object. [The allocator test](../tests/conformance/cases/library/polymorphic-allocate.cpp)
checks dynamic dispatch, unequal-allocator moves and cleanup on failure.

## Native freestanding allocation

With `-ffreestanding` the native default allocation functions use a
[shared 64 KiB arena](../lib/c++/include/__cf/freestanding_heap).
The allocator locks the arena while finding or returning a contiguous
run, rounds sizes to the default allocation alignment, and respects
over-aligned requests. A zero-sized request occupies one unit.
Bookkeeping lives outside the arena. Freeing adjacent runs makes the
combined space available to a larger request.

Fragmentation or alignment can exhaust the arena before 64 KiB of
requested storage is in use. The lock is released before calling the
new-handler, so it can free storage and allow a retry. The
[freestanding tests](../tests/programs/freestanding_heap.cpp) cover
exhaustion and reuse. Hosted native builds keep the C allocator and
the VM keeps its tracked allocations.

During constant evaluation an allocator block records the element
type and array extent separately from the lifetime of each element.
Constructing a single element permits a [downcast](../tests/conformance/cases/language/constexpr-downcast-array.cpp)
back into its array while leaving the other elements uninitialized.

## Explicitly construct an object

C++23's [`std::start_lifetime_as` and `std::start_lifetime_as_array`](https://timsong-cpp.github.io/cppwp/n4950/obj.lifetime) provide four cv overloads. The new object uses the representation in the original storage. The frontend checks the implicit lifetime requirements for a single object as well as the complete type requirements for both forms. The native target preserves the address and does not invoke constructors. The VM also checks the byte count, alignment, and reachable range. The scope of the returned pointer is limited to the created object or array. Zero-length calls do not create elements, preserving the original address and object state.

[pointers represent](../tests/conformance/cases/library/lifetime-as-pointer.cpp) use cases that read the pointed-to object after copying bytes. [Non-trivial elements](../tests/conformance/cases/library/lifetime-as-nontrivial.cpp) use cases construct the used elements individually. The VM can distinguish [retained old bytes](../tests/conformance/cases/library/lifetime-as-restart.cpp) from [illegal reads on invalidated objects](../tests/conformance/cases/vm/lifetime-as-expired.cpp), and reports errors for illegal `bool` representations created directly. Nested non-implicit lifetime members, all invalid representations, and arbitrary aliasing relationships are not yet fully handled.

C++26 [`std::start_lifetime`](vm.md#starting-only-the-array-lifetime) only begins the lifetime of the aggregate object itself. `std::inplace_vector` establishes the embedded array through it, calling `construct_at` individually when filling the prefix.

## Check boundaries

The VM records newly created objects using allocation regions, offsets, and types, and separately verifies the size and alignment of global allocations, the scalar or array category of `new` expressions, and the element type and count of allocator blocks. There is no complete model for free-managed user memory pools, all object replacement scenarios, arbitrary aliasing, or cross-thread interleaving. The runtime does not prove that every unexecuted path is free of undefined behavior. [Exception records](threads.md#exceptions) can cross thread boundaries within a cfcpp program. Native class layout and target ABI compatibility remain incomplete.

[Standard tests](../tests/conformance/README.md)and[implementation strategy regressions](../tests/frontend.py)are recorded separately. `std::allocator` The timing and number of calls to global functions, as well as whether coroutine frame allocation can be omitted, are determined by the implementation. The regression suite separately checks the number of calls currently chosen by cfcpp.

~~~sh
python3 tests/conformance/run.py --filter 'global-new-|class-new-|allocator-storage-' --strict
python3 tests/run.py build/bin -k replacement_allocation
~~~
