# Futures and asynchronous providers

[The target `<future>` header](../lib/c++/include/future) supports values,
lvalue references and void results. This page describes the library and
its [shared state](../lib/c++/include/__cf/future_state). The unrelated
[`-std=future` option](future.md) selects an experimental language mode.

## Storing and observing results

A [promise](../lib/c++/include/__cf/promise) serializes its setters. A
failed copy or move leaves the result storage available for another
attempt. Retrieval uses a separate atomic flag so that `get_future()`
can run concurrently with a setter. A second retrieval raises
`future_already_retrieved`. A second completion raises
`promise_already_satisfied`. A moved-from provider reports `no_state`.

The shared state distinguishes a stored result from a published result.
With `set_value_at_thread_exit`, `set_exception_at_thread_exit` or
`make_ready_at_thread_exit`, the state keeps itself alive until the
[thread exit actions](synchronization.md#condition-variables) run. Destroying
a provider before it stores any result publishes a `broken_promise`
exception to an outstanding reader.

A release store publishes the value or exception. An acquire load
observes readiness, including on the fast path of a timed wait. Waiting
uses the same [address queues](synchronization.md#address-based-waits)
as mutexes. An exception is rethrown by `get()`, so `wait()` can finish
normally for an exceptional result.

| [Reader](../lib/c++/include/__cf/future_reader) | Object result | Reference result | After `get()` |
| --- | --- | --- | --- |
| `future<R>` | Moves out the value | Returns the original reference | Invalid, including on exception |
| `shared_future<R>` | Returns a const reference | Returns the original reference | Can be read again |

## Starting work

[`async`](../lib/c++/include/__cf/async) materializes the decayed callable
and arguments in the caller. With both policies enabled it first tries
to create a worker. If no worker can be created because resources are
unavailable, it retains those same arguments for deferred execution.

- The deferred policy waits for a non-timed operation. One reader
  changes the state from deferred to pending and invokes the callable
  on its own thread. Timed waits return `deferred` before this transition
  and can time out while the invocation is running.
- The asynchronous policy publishes at thread exit, after TLS destruction.
  A separate handle held by the readers joins the worker once. The last
  reader joins even if no reader requested the value.

[`packaged_task`](../lib/c++/include/__cf/packaged_task) keeps the callable
and its allocator in the same allocation as the state. Resetting the
task moves its callable into a fresh state and abandons the old state.
Readers of a completed state retain the old result. The
[C++26 allocator change](https://www.open-std.org/Jtc1/sc22/wg21/docs/papers/2025/p3503r3.html)
adds an allocator-extended constructor to `packaged_task` and removes
the `uses_allocator` specialization for `promise`. The allocator-extended
`promise` constructor remains available in all three editions.

## Verification

~~~sh
make conformance TEST_FLAGS='--strict --filter "/future-"'
python3 tests/run.py build/bin Source.test_blocking_synchronization
~~~

The [four-reader test](../tests/programs/future_threads.cpp) publishes
256 results, including 64 exceptions, and races readers to start 256
deferred tasks. The tests cover specific schedules. Thread creation
failure and destruction order with external TLS runtimes need additional
platform testing.
