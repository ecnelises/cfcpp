# Waiting and synchronization

## Address-based waits

[`atomic<T>` and `atomic_ref<T>`](../lib/c++/include/__cf/atomic_ops)
wait for a change in the value representation. A wait on a floating
object compares its bits, including the sign of zero and NaN payload.
References to the same object use the address of the underlying storage.
A transient change back to the original value can go unobserved.

The [wait queues](../lib/c++/include/__cf/park) are shared across translation
units. Each blocked operation lends a list node and a four-byte signal word
from its own stack. A pointer hash selects one of 64 queues. The full
address selects the eligible waiters within that queue. Different objects
in a queue can use different widths, including a single byte.

1. The waiter checks the user value and links its node under the queue lock.
2. It releases the queue lock, checks the value again and asks the platform
   to block only if its signal word still holds zero.
3. A notifier changes one or all matching signal words to one before waking
   their owners. The lock keeps the nodes alive throughout the wake call.
4. The waiter unlinks the node and checks the user value after waking.
   An interruption or spurious wake cannot complete an unchanged wait.

| Hosted target | Compare and block | Wake |
| --- | --- | --- |
| Linux | [`FUTEX_WAIT_PRIVATE`](https://man7.org/linux/man-pages/man2/FUTEX_WAIT.2const.html) | [`FUTEX_WAKE_PRIVATE`](https://man7.org/linux/man-pages/man2/FUTEX_WAKE.2const.html) |
| Windows | [`WaitOnAddress`](https://learn.microsoft.com/en-us/windows/win32/api/synchapi/nf-synchapi-waitonaddress) | [`WakeByAddressAll`](https://learn.microsoft.com/en-us/windows/win32/api/synchapi/nf-synchapi-wakebyaddressall) |
| Darwin | [`__ulock_wait`](https://github.com/apple-oss-distributions/xnu/blob/main/bsd/sys/ulock.h) with `UL_COMPARE_AND_WAIT` | `__ulock_wake` with `ULF_WAKE_ALL` |
| Checked VM | `__cf_wait_word` suspends the guest | `__cf_wake_word` makes matching guests runnable |

Native freestanding builds poll the value. The Darwin interface is a
private system ABI. The PE and Mach-O tests model these calls in the
[instruction emulator](../tests/thread_model.py). Real-system testing
and validation of other OS versions remain open. The implementation
covers the scalar atomic types accepted by the compiler. It has no
lock-free guarantee for the wait queues themselves.

## Counting and phases

A [semaphore](../lib/c++/include/semaphore) holds a nonnegative permit
count. An acquisition atomically consumes one permit. A release changing
zero to a positive value wakes contenders, including when the update
supplies several permits. The caller-specified minimum maximum is the
capacity, with a lower bound of one. The default is `PTRDIFF_MAX`.

The [timeout helpers](../lib/c++/include/__cf/timeout) convert relative
timeouts into steady deadlines. They round up sub-nanosecond intervals,
saturate large positive durations and recheck the requested clock after
an interruption or an early wake. Kernel timeouts use nanoseconds on
Linux, microseconds on Darwin and milliseconds on Windows.

A [latch](../lib/c++/include/latch) opens when its count first reaches
zero and stays open. Each [barrier](../lib/c++/include/barrier) arrival
instead belongs to a phase. The last arrival runs the completion step,
even when nobody calls `wait`. It then resets the remaining count for
the next phase, publishes the new phase and wakes the waiters.
`arrive_and_drop` also reduces the number of participants expected
in all later phases. An arrival token records the barrier and phase.
The VM checks for wrong-owner tokens, stale tokens and invalid counts.

## Verification

~~~sh
make conformance TEST_FLAGS='--strict --filter "/(atomic-wait-|latch-|barrier-|semaphore-)"'
python3 tests/run.py build/bin Source.test_blocking_synchronization \
  Checked.test_wait_without_notifier
~~~

[Colliding addresses](../tests/programs/atomic_waiters.cpp) exercise
targeted wakeups on four simultaneous byte handoffs. The
[two-unit test](../tests/conformance/cases/library/atomic-wait-units.cpp)
checks queue identity across translation units. The
[phase and pipeline test](../tests/programs/barrier_threads.cpp) checks
512 completion steps and 8,192 values sent through a 17-slot ring.
The tests cannot exhaust all schedules or prove the absence of races.
