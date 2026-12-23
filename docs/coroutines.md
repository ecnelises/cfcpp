# Coroutines and Suspension Points

Use the `dcl.fct.def.coroutine` of [N4861](https://timsong-cpp.github.io/cppwp/n4861/dcl.fct.def.coroutine), [N4950](https://timsong-cpp.github.io/cppwp/n4950/dcl.fct.def.coroutine), and [N5050](https://timsong-cpp.github.io/cppwp/n5050/dcl.fct.def.coroutine) as the entry point. The target header [coroutine](../lib/c++/include/coroutine) works in conjunction with the compiler to implement `coroutine_traits`, typed and erased type `coroutine_handle`, no-op coroutines, comparisons, hashing, and two basic waiters.

## Trace a single execution

After building from the project root and setting PATH, inspect the [same generator](../tests/conformance/cases/language/coroutine-yield-loop.cpp) at three levels.

~~~sh
src=tests/conformance/cases/language/coroutine-yield-loop.cpp
cfcpp --emit-ast --target=vm "$src" > build/yield.ast.json
cfcpp-fe --target=vm "$src" > build/yield.ir.json
cfcpp-opt -O2 build/yield.ir.json > build/yield.opt.json
cfcpp-opt --verify build/yield.opt.json
cfcpp-vm --json build/yield.opt.json
~~~

`seq` Each resume continues from the previous suspension point. The six `co_yield` calls sequentially place 2, 4, 6, 8, 10, and 12 into the promise. One more resume reaches the final suspension point. `main` obtains the sum before destroying the frame, and the `result` output by the VM should be 42.

## From the semantic tree to CFIR

[The frontend](../src/front/coroutine.cpp) instantiates `std::coroutine_traits` using the function return type and parameter types, with the implicit object parameter also participating in the selection. The semantic tree records the promise construction, return object generation, initial suspension, function body, exception handling, and final suspension. The await expression retains the awaiter, ready test, suspend operation, and resume result. An explicit `co_await` also looks up `await_transform`. `co_yield` enters the await protocol via `yield_value`, and `co_return` invokes `return_void` or `return_value` based on the operand.

[The conversion process](../src/front/lower_coroutine.cpp) generates two regular CFIR functions. The original entry point selects the allocation function, saves the arguments, starts the coroutine, and returns the result. The private `.coro.step` function enters the initialization, resumption, or destruction path based on the action and suspension point number. The first 16 bytes of the frame store the entry address, state, and final suspension flag, followed by the promise. After constructing the resumption and cancellation edges, the middle end computes the dominance relationships of the control flow. If a register definition does not dominate a reachable use point, the value is stored in the frame and reloaded at the corresponding use point.

- `await_suspend` can synchronously resume or destroy the current coroutine. The temporary parameters and return handle of this call must be stored independently; see [for handover after destruction](../tests/conformance/cases/language/coroutine-destroy-transfer.cpp).
- When a waiter returns another handle, the entry or `resume` loop yields execution after the current call returns. [640 suspended frames](../tests/conformance/cases/language/coroutine-transfer-chain.cpp) The driver regression sets the VM nested call limit to 18, verifying IR and executing under two optimization levels.
- When destroying from a suspension point, first clean up any incomplete full expressions, then clean up active local objects, promises, and parameter copies in reverse order, skipping `await_resume`. If `unhandled_exception` throws, retain the final suspended state for the holder to clean up.

## Standard Library Generator

[The generator header](../lib/c++/include/generator)utilizes the coroutine protocol and single-pass input iterators. `begin()` It starts the root coroutine, which cannot be invoked repeatedly. Each increment of the iterator resumes the currently active leaf. The awaiter holds the delegated generator. Once a child coroutine reaches its final suspension point, it returns control to the parent coroutine, exceptions propagate along the same chain, and early exit from the loop releases resources layer by layer according to ownership.

The dereference result of `std::generator<int>` is `int&&`. When yielding a left value, a copy is stored within the awaiter. `std::generator<int&>` can be used to modify the original object. Ordinary ranges introduced by `std::ranges::elements_of` yield elements one by one through an auxiliary coroutine. The ordinary range overload in [N4950](https://timsong-cpp.github.io/cppwp/n4950/coro.generator.promise) is `noexcept`, and [N5050](https://timsong-cpp.github.io/cppwp/n5050/coro.generator.promise) removed that specification and added a dedicated overload for receiving left-value generators, which transfers ownership.

[Binary tree traversal](../examples/generator.cpp) stops consuming after the 4th value. Using `cfcpp --run --json examples/generator.cpp` you can observe the sequential output of 7, 9, 11, 19 and the final return value 0. `std::pmr::generator` can delegate frame allocation to a [memory resource](memory-resources.md). The allocator is rebound to units of 16 bytes in both size and alignment. Each allocation places the corresponding deallocation function and a copy of the allocator after the frame, supporting the runtime provision of different allocators.

## Boundary

The frame layout and runtime calling convention are private to cfcpp and are not guaranteed to be compatible with external C++ ABIs. The current frame slots support a maximum alignment of 16 bytes. The implementation does not fully cover overload resolution for classes with both member and non-member waiting operators, dependent contexts, all cleanup combinations upon allocation and initialization failures, or cross-thread recovery. The VM has [independent execution checks](vm.md), which cannot exhaustively cover unexecuted branches or all concurrent scheduling scenarios.
