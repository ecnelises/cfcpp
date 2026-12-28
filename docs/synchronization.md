# Waiting and synchronization

## Integral deadlines

The [timeout helpers](../lib/c++/include/__cf/timeout) scale integral
clock readings to a common tick period in two unsigned words before
comparing them. This avoids a signed overflow when comparing an
[extreme deadline](../tests/conformance/cases/library/condition-any-extreme-time.cpp)
in seconds with a clock in nanoseconds. Positive waits round up at
nanosecond precision. After a bounded wait the caller consults the clock
again. Floating and user-defined clock representations follow the
ordinary duration arithmetic path.

## Atomic operations

The [atomic interface](../lib/c++/include/atomic) provides ordinary
and volatile operations on trivially copyable values. The non-member functions
deduce the value type from the atomic argument before converting the
other operands. [The C++23 compatibility header](../lib/runtime/include/stdatomic.h)
introduces the global aliases and functions listed in
[stdatomic.h.syn](https://timsong-cpp.github.io/cppwp/n4950/stdatomic.h.syn).
The function-like macro `_Atomic(T)` names `std::atomic<T>`.

In C++26, non-volatile operations can run in constant evaluation.
Notifications then have no observers. A wait can complete if its value
has already changed. `atomic_ref::address()` preserves the qualifiers
of the referenced object. A reference to a const object allows reads
and waits and excludes mutations and notifications.

The [reduction operations](https://timsong-cpp.github.io/cppwp/n5050/atomics.types.memop)
use a compare-exchange loop. The `store_*` operations accept relaxed,
release and sequentially consistent ordering. The current backends
use sequentially consistent machine operations for all three.
Floating extrema share [the mathematical implementation](../lib/c++/include/__cf/binary_float).
For mixed zeros the minimum is negative and the maximum is positive.
`fetch_fminimum` and `fetch_fmaximum` propagate a NaN. The `_num`
variants and the implementation's `fetch_min` and `fetch_max` select
the numeric operand when exactly one value is a NaN.

### Memory orders in checked CFIR

The [lowering](../src/front/atomic.cpp) passes an optional trailing
`i32` register for the order on `atomic_load`, `atomic_store`,
`atomic_exchange` and `atomic_fence`. On `atomic_compare` the optional
success and failure registers travel together, after the desired value.
A fence has immediate 0 for a thread fence and 1 for a signal fence.
Operations without order operands use sequential consistency.
The [verifier](../src/ir/graph.cpp) checks the arities and operand types.

| Order | relaxed | consume | acquire | release | acq_rel | seq_cst |
|---|---|---|---|---|---|---|
| CFIR value | 0 | 1 | 2 | 3 | 4 | 5 |

[Thread schedule analysis](ANALYSIS-VM.md#thread-schedules) tracks
publication on the selected path. It treats consume as acquire in all
three modes, matching the [C++26 compatibility rule](https://timsong-cpp.github.io/cppwp/n5050/depr.atomics.order).
The native backends retain their existing stronger instructions.

## Atomic records

Scalars up to eight bytes use native atomic instructions. Larger
objects and class types use [address-based locks](../lib/c++/include/__cf/atomic_lock)
shared by all translation units. These locks protect the value only.
Waiting and notification use separate queues. Constant evaluation needs
no shared lock. A volatile `atomic_ref` requires lock-free operations.

An [atomic reference](../tests/conformance/cases/library/atomic-ref-noncopyable.cpp)
can refer to a trivially copyable record whose copy and move constructors
are deleted. The wait predicate and compare-exchange helpers borrow their
arguments. To return such a value, the atomic operation materializes a
prvalue of the same type. The storage copy retains [pointer members](../tests/conformance/cases/library/atomic-ref-pointer-copy.cpp)
during C++26 constant evaluation. The ordinary `bit_cast` restriction on
pointer subobjects remains in force.

[The front end](../src/front/atomic.cpp) lowers a value representation
comparison into integer comparisons, bit-field extractions and counted
loops over array elements. It ignores padding that never participates
in a value, including unnamed bit-fields. It does not invoke overloaded
address or comparison operators. The compiler treats the value bits of
all union alternatives as significant. Indeterminate bits shared with
an inactive alternative can prevent a successful comparison. A target
with 16-byte `long double` storage still uses the compiler's binary64
value representation.

[Four concurrent writers](../tests/programs/atomic_records.cpp) update
one ledger through separate references and exchange snapshots through
an owning atomic. The test verifies the sum, checksum and all four
individual counters. A [two-file test](../tests/conformance/cases/library/atomic-record-units.cpp)
exercises concurrent updates and a subsequent wake across object files.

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

On native hosts, a thread contending for a queue lock checks the busy
word with bounded relaxed loads before yielding. Only the exchange
acquires ownership. This handles the overlap between an awakened
waiter and a notifier still holding the lock. The VM continues to yield
on the first collision so other guests can run. [Collision tests](../tests/programs/atomic_waiters.cpp)
exercise individual handoffs and simultaneous notifications.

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
has no lock-free guarantee for the wait queues themselves.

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

Integral absolute times are split into whole seconds, nanoseconds and
an exact residual fraction. This permits [different clock periods](../tests/conformance/cases/library/condition-coprime-deadline.cpp)
whose common denominator exceeds `intmax_t`. Subtracting before rounding
keeps large, nearby deadlines distinct. The [interval tests](../tests/programs/wait_deadlines.cpp)
check two-word seconds, signed and unsigned counts, borrowing and saturation
independently of scheduling. [Floating timeouts](../tests/conformance/cases/library/thread-fractional-period.cpp)
scale in floating point and clamp before integer conversion. Floating
absolute times remain subject to rounding at the clock's epoch.

A [latch](../lib/c++/include/latch) opens when its count first reaches
zero and stays open. Each [barrier](../lib/c++/include/barrier) arrival
instead belongs to a phase. The last arrival runs the completion step,
even when nobody calls `wait`. It then resets the remaining count for
the next phase, publishes the new phase and wakes the waiters.
`arrive_and_drop` also reduces the number of participants expected
in all later phases. An arrival token records the barrier and phase.
The VM checks for wrong-owner tokens, stale tokens and invalid counts.

## Mutexes and lock ownership

An [exclusive mutex](../lib/c++/include/__cf/mutex) stores the ID of
its owner. The transition from zero to the current thread ID acquires
ownership. Recursive variants also count acquisitions by the owner.
Only the final release clears the ID and wakes waiters. The recursive
limit is `UINT_MAX`.

A [shared mutex](../lib/c++/include/shared_mutex) has one exclusive state,
one unlocked state and a positive count for up to `PTRDIFF_MAX` readers.
A waiting writer inhibits new readers. Readers resume when the last
writer leaves or abandons its attempt, including when a user clock throws.
Neither implementation guarantees fair scheduling. The VM checks
exclusive ownership on unlock and detects an empty reader count. It
does not track the identity of each reader.

[`unique_lock` and `shared_lock`](../lib/c++/include/__cf/lock_ops) keep
the mutex address separate from the ownership bit. A move transfers
both. `release()` transfers responsibility for unlocking to the caller.
The [multi-lock algorithms](../lib/c++/include/__cf/lock_algorithm) store
type-erased operations on the stack. Only the first lock in a round
can block. The remaining acquisitions use `try_lock`. A failed attempt
releases the acquired prefix in reverse order. `std::try_lock` returns
the failing index. `std::lock` retries with the contended object first,
alternating with the lowest-addressed lock object after repeated
contention. Opposite orders over the same set of objects then have a
common starting point even under deterministic round-robin scheduling.
Distinct wrappers for the same mutex may have different addresses.
An exception releases the same prefix before propagating.

[`call_once`](../lib/c++/include/mutex) elects one active call at a
time. When the callable returns, an acquire load of the completed state
publishes its writes to passive callers. An exception resets the flag
and wakes contenders to retry.

## Condition variables

[`condition_variable` and `condition_variable_any`](../lib/c++/include/condition_variable)
publish a wait node before releasing the caller's lock. A notification
during the unlock sets the node's signal word, so a subsequent system
call cannot sleep through the notification. Each waiter unlinks its
node before reacquiring the lock. A scope guard restores ownership
when a user clock throws. Failure to restore ownership calls
`terminate`. The checked VM also diagnoses a missing lock on entry
to `condition_variable::wait`.

Interruptible waits register a stop callback on the calling thread's
own wait node. A stop request wakes that waiter independently of
ordinary notifications to other threads. The callback registration
ends before the node leaves the stack. Predicate overloads evaluate
the predicate under the caller's lock, including one final check on
timeout or cancellation.

[`notify_all_at_thread_exit`](../lib/c++/include/__cf/exit_actions) holds
the supplied lock until the current thread's local destructors have
run. An exit runner drains earlier TLS entries before processing the
pending actions. A destructor can register more actions while that
drain is in progress. The
[C++20](https://timsong-cpp.github.io/cppwp/n4861/thread.condition.nonmember)
and [C++23](https://timsong-cpp.github.io/cppwp/n4950/thread.condition.nonmember)
editions unlock before notifying. The
[C++26](https://timsong-cpp.github.io/cppwp/n5050/thread.condition.nonmember)
edition notifies before unlocking. Keep the condition variable alive
through the notification, even when a waiter wakes spuriously.

## Verification

~~~sh
make conformance TEST_FLAGS='--strict --filter "/(atomic-|stdatomic-|latch-|barrier-|semaphore-|mutex-|condition-)"'
python3 tests/run.py build/bin Source.test_blocking_synchronization \
  Checked.test_wait_without_notifier
~~~

[Colliding addresses](../tests/programs/atomic_waiters.cpp) exercise
targeted wakeups on four simultaneous byte handoffs. The
[two-unit test](../tests/conformance/cases/library/atomic-wait-units.cpp)
checks queue identity across translation units. The
[phase and pipeline test](../tests/programs/barrier_threads.cpp) checks
512 completion steps and 8,192 values sent through a 17-slot ring.
The [mutex test](../tests/programs/mutex_threads.cpp) uses four threads
to retry initialization after three exceptions, acquire three different
mutex types in opposite orders and check snapshots under a shared lock.
The [condition variable test](../tests/programs/condition_threads.cpp)
hands off 2,048 values and races cancellation against broadcasts in
64 groups of three waiting threads.
The tests cannot exhaust all schedules or prove the absence of races.
