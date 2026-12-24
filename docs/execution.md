# Senders, schedulers, scopes and tasks

`-std=c++26` enables the sender and receiver interfaces in
[`<execution>`](../lib/c++/include/execution). The earlier
[execution policies](algorithms.md) remain available in all three modes.
The examples below use [N5050](https://timsong-cpp.github.io/cppwp/n5050/execution.syn).

```cpp
#include <execution>
#include <tuple>
#include <utility>

int main() {
  using namespace std::execution;
  auto work = when_all(just(6), just(7))
            | then([](int a, int b) { return a * b; });
  auto result = std::this_thread::sync_wait(std::move(work));
  return std::get<0>(*result);
}
```

## Connecting a sender

[Environment queries](../lib/c++/include/__cf/exec_env) select the first
matching property. The default child environment forwards queries marked
as forwarding. `write_env` supplies properties in front of those inherited
from the receiver. `read_env` computes its value when the operation starts.

The [signature query](../lib/c++/include/__cf/exec_sender) calls the sender's
static `get_completion_signatures<Self, Env>()` or its one-argument form.
Omitting the environment can report a dependent sender. With an environment,
the library [transforms](../lib/c++/include/__cf/exec_transform) a sender in
its value completion domain and then in its start domain before computing
signatures or connecting it. A custom domain can also implement
`apply_sender` for an eager consumer.

[`tag_of_t<S>`](https://timsong-cpp.github.io/cppwp/n5050/exec.snd.expos)
tests a structured binding of the sender in an unrelated context. A tag
needs a second binding for data. The [front end](../src/front/traits.cpp)
uses the ordinary decomposition rules for access, base classes, tuple
protocol customization and the value category of the sender. An invalid
binding or an invalid copy of the first element can discard a candidate
during substitution.

`connect` constructs an operation state. The caller keeps the state at a
stable address until a completion operation begins. The [unary adaptors](../lib/c++/include/__cf/exec_adapt)
store the receiver and bound arguments alongside a directly constructed
child state. `then`, `upon_error` and `upon_stopped` transform one channel.
The [`let_*` adaptors](../lib/c++/include/__cf/exec_let) retain a tuple
of arguments for the lifetime of the next operation, including when the
callback returns a sender that borrows one of them.

## Scheduling and completion

A [`run_loop`](../lib/c++/include/__cf/exec_loop) owns a FIFO queue with a
single consumer. The queue links nodes in the operation states. A worker
parks on a sequence number when the queue is empty. `finish()` wakes it
and pending work drains before `run()` returns. An `inline_scheduler`
completes on the calling thread.

The [completion queries](https://timsong-cpp.github.io/cppwp/n5050/exec.snd.general)
describe the resource that can deliver a given completion. For
`then`, `upon_error`, `upon_stopped`, `bulk` and `into_variant`,
the [attribute implementation](../lib/c++/include/__cf/exec_channels)
uses the same transformation of child signatures as the adaptor.
It collects the input tags that can produce the requested output tag.
Other forwarding queries still go to the child.

| Example | Completion resource |
| --- | --- |
| [Recover the only error](../tests/conformance/cases/library/exec-upon-error-source.cpp) | The resulting value uses the child's error scheduler. |
| [Throw in a continuation](../tests/conformance/cases/library/exec-then-throw-source.cpp) | If the child can only send values, an exception uses its value scheduler. |
| [Forward errors and catch exceptions](../tests/conformance/cases/library/exec-then-mixed-source.cpp) | The error domain combines both input domains. No single scheduler is reported. |
| [Transfer an error to a loop](../tests/conformance/cases/library/exec-delivery-real-loop.cpp) | Successful scheduling delivers the saved error on that loop. |

An output with no contributing tag has no completion attributes.
Several signatures from one input tag share its scheduler. Distinct
tags may refer to different scheduler instances of the same type.
In that case cfcpp conservatively omits the scheduler query. Domain
queries use a common type when available and otherwise an
`indeterminate_domain` with duplicate types removed.

`starts_on` selects where to initiate work. `continues_on` retains the
completion and schedules its delivery. Its
[delivery attributes](../lib/c++/include/__cf/exec_transfer) distinguish a
saved result delivered by successful scheduling from an error or stop
produced by the scheduling operation itself. A child with no possible
completions never starts delivery. `on` can return to the original
scheduler. [`sync_wait`](../lib/c++/include/__cf/exec_wait) runs a private
loop on the waiting thread, makes that scheduler available to the sender,
and returns a tuple in an optional. A stopped completion returns an empty
optional. An error is rethrown, with an `error_code` converted to
`system_error`. Use `sync_wait_with_variant` when several value signatures
are possible.

[`when_all`](../lib/c++/include/__cf/exec_all) starts its children with a
shared stop source. Each child writes its own result slot. The last arrival
delivers the values in argument order, the first error, or a stopped
completion. An error takes precedence over cancellation. A stop callback
counts itself as another pending arrival while it requests cancellation,
since a child can complete synchronously during that call.

## Parallel execution

[`get_parallel_scheduler()`](../lib/c++/include/__cf/exec_pool) shares a
process-wide pool. The pool starts lazily with two to four workers based
on the hardware concurrency hint. Each worker consumes one queue. A
rotating counter chooses the first queue for each submission. The pool
divides a range into contiguous pieces with sizes differing by at most
one. It submits at most one piece per worker, including for
`bulk_unchunked`, where the worker invokes the proxy once per index.
A zero extent still schedules the completion.

[Bulk transformation](../lib/c++/include/__cf/exec_parallel) sends
`par` and `par_unseq` work to the backend with the original shape.
`seq` and `unseq` use one backend item for the whole range. The operation
stores the child values until all callbacks have finished. Workers
share the function and arguments. The caller must synchronize conflicting
accesses. An exception from one worker is retained until all pieces
finish and reaches the receiver as an `exception_ptr`.

A program can replace
[`query_parallel_scheduler_backend`](https://timsong-cpp.github.io/cppwp/n5050/exec.parschedrepl.query).
Each scheduler keeps shared ownership of the selected backend. The
[receiver proxy](../lib/c++/include/__cf/exec_backend) provides 256 bytes of
aligned temporary storage. A backend can use this storage up to the
first completion call. The proxy supports `try_query<inplace_stop_token>`
with `get_stop_token`. It preserves an existing in-place token, returns a
disconnected token for an unstoppable source and bridges other token types
through a callback. Other queries or result types return `nullopt`.

[`task_scheduler`](../lib/c++/include/__cf/exec_task_scheduler) erases
an infallible scheduler. Comparisons use the original scheduler type and
value, including across wrappers with different allocators. Its backend
uses the supplied allocator for ownership and for operations too large
to fit in the proxy storage.

## Coroutines and tasks

A coroutine can [await a sender](https://timsong-cpp.github.io/cppwp/n5050/exec.as.awaitable)
by deriving its promise from `with_awaitable_senders<Promise>` or using
`as_awaitable` directly. A value completion resumes it with no value, one
decayed value or a tuple. An error resumes it with an exception. A stopped
operation transfers control through the promise's `unhandled_stopped()`.
The reverse path in [`connect`](../lib/c++/include/__cf/exec_await)
turns an awaitable into an operation. Its coroutine suspends before calling
the receiver, which can destroy the operation during the call.

```cpp
#include <execution>
#include <tuple>

using namespace std::execution;

task<int> product() {
  auto args = co_await when_all(just(6), just(7));
  co_return std::get<0>(args) * std::get<1>(args);
}

int main() {
  auto result = std::this_thread::sync_wait(product());
  return std::get<0>(*result);
}
```

A [`task<T, Environment>`](../lib/c++/include/__cf/exec_task) owns a
suspended frame. Connecting an rvalue transfers ownership to the
[operation](../lib/c++/include/__cf/exec_task_state). Starting the operation
associates its receiver, start scheduler and environment with the promise.
The default scheduler type is `task_scheduler`. Awaited work can run on
another scheduler. [`affine`](../lib/c++/include/__cf/exec_affine) routes
completion back to the start scheduler when it is infallible. Choosing
`inline_scheduler` as the environment's `start_scheduler_type` allows the
task to resume directly on a worker.

The first stop token query sets up cancellation. If the receiver supplies
the expected token type by value, the task uses it directly. Otherwise a
callback connects the receiver's token to the task's stop source. For an
unstoppable receiver the built-in token types use a disconnected token.

The [promise](https://timsong-cpp.github.io/cppwp/n5050/task.promise)
stores results outside the frame. It destroys the frame before publishing
a value, a stop or an error. A task can use `co_yield with_error{e}` when
exactly one declared error type accepts the argument. The promise converts
the error after destroying the frame. An unhandled exception terminates
if the error set omits `set_error_t(std::exception_ptr)`.
Tasks and generators share the [frame allocator](../lib/c++/include/__cf/coroutine_allocator)
and the [16-byte alignment limit](coroutines.md).

## Structured lifetime

A [counting scope](../lib/c++/include/__cf/exec_scope) admits up to
`SIZE_MAX / 8` associations. Closing the scope prevents new associations.
Joining an empty scope completes inline. Otherwise the final release
detaches all waiters and schedules each waiter on its start scheduler.
A scope that has acquired an association requires a join before destruction.
`counting_scope` also propagates a stop request to wrapped work.

[`spawn`](../lib/c++/include/__cf/exec_spawn) starts work with a void or
stopped completion. [`spawn_future`](../lib/c++/include/__cf/exec_spawn_future)
returns a move-only sender for the result. It exposes the
[saved value, error and stopped signatures](../tests/conformance/cases/library/exec-future-signatures.cpp)
directly, since no separate scheduling step delivers the result.

An explicit allocator in the environment takes precedence over one from
the wrapped sender. Both algorithms keep an association until the allocated
state has been destroyed and deallocated, so joining also synchronizes
with allocator cleanup.

There is a lifetime issue in the exposition of
[`spawn_future`](https://timsong-cpp.github.io/cppwp/n5050/exec.spawn.future).
A stop request can leave the producer queued. Destroying the shared state
when the consumer stops would end the producer's operation before its
[completion](https://timsong-cpp.github.io/cppwp/n5050/exec.async.ops).
cfcpp lets the producer retain its own reference. A consumer can finish
with `set_stopped` immediately, while a join waits for the producer.
The consumer queries its stop token through the receiver environment.

## Checks and limits

[The thread test](../tests/programs/execution_threads.cpp) races publication
against cancellation, checks allocator balance at each join, queues work
from three producers and synchronizes two throwing or successful children
at a barrier. The [pool test](../tests/programs/parallel_scheduler.cpp)
checks disjoint index coverage with concurrent submissions, cancellation
and throwing callbacks. The [task test](../tests/programs/execution_tasks.cpp)
checks nested operations on two workers, frame lifetime, cancellation and
exception delivery. To run the [clause tests](../tests/conformance/README.md)
on the VM and the build host, use the `exec-` prefix from the project root.

~~~sh
python3 tests/conformance/run.py --bin build/bin --strict -j2 \
  --filter '^(library|diagnostics)/exec-' \
  --json build/execution.json --junit build/execution.xml
~~~

Some combinations of completion scheduler
queries, custom domains, throwing stop callbacks and allocator-aware
adaptors still need coverage. Bulk work outside a customized domain runs sequentially.
Long chains of synchronous sender completions can exhaust the thread stack
or the VM call depth.
