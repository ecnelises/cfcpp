# Senders, schedulers and scopes

`-std=c++26` enables the sender and receiver interfaces in
[`<execution>`](../lib/c++/include/execution). The earlier
[execution policies](algorithms.md) remain available in all three modes.
The examples below use [N5050](https://timsong-cpp.github.io/cppwp/n5050/execution.syn).

```cpp
#include <execution>
#include <tuple>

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

`starts_on` selects where to initiate work. `continues_on` retains the
completion and schedules its delivery. `on` can return to the original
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

## Structured lifetime

A [counting scope](../lib/c++/include/__cf/exec_scope) admits up to
`SIZE_MAX / 8` associations. Closing the scope prevents new associations.
Joining an empty scope completes inline. Otherwise the final release
detaches all waiters and schedules each waiter on its start scheduler.
A scope that has acquired an association requires a join before destruction.
`counting_scope` also propagates a stop request to wrapped work.

[`spawn`](../lib/c++/include/__cf/exec_spawn) starts work with a void or
stopped completion. [`spawn_future`](../lib/c++/include/__cf/exec_spawn_future)
returns a move-only sender for the result. An explicit allocator in the
environment takes precedence over one from the wrapped sender. Both
algorithms keep an association until the allocated state has been destroyed
and deallocated, so joining also synchronizes with allocator cleanup.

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
at a barrier. The [clause tests](../tests/conformance/cases/library) use
the `exec-` prefix.

Automatic tag dispatch currently recognizes tuple-like senders and senders
with a `tag` or `__tag` field. Some combinations of completion scheduler
queries, custom domains, throwing stop callbacks and allocator-aware
adaptors still need coverage. The default bulk path runs sequentially.
Coroutine integration, tasks and the parallel scheduler are incomplete.
