# Safe reclamation

C++26 provides two ways to let a reader finish using an object while
a writer removes it from a shared data structure. Both implementations
use [short critical sections](synchronization.md) for bookkeeping and
invoke user deleters after leaving those sections.

## Hazard pointers

A default-constructed [holder](../lib/c++/include/hazard_pointer) is
empty. `make_hazard_pointer()` registers a slot with an initially null
address. Moving or swapping a holder transfers the slot without changing
the address. Only the owner writes that address. To protect an atomic
source the reader publishes a tentative address, reads the source
again and retries on a mismatch. The retry path never dereferences
the discarded pointer.

The [registry](../lib/c++/include/__cf/hazard) snapshots each slot once
per scan. Under the [protection epoch rules](https://timsong-cpp.github.io/cppwp/n5050/saferecl.hp.general)
a protected object must remain available to earlier readers. The
implementation conservatively retains every retired object whose
address appears in the snapshot. Each slot has space for one retirement
record. When its association changes, the next scan can move the
record to [another protector](../tests/conformance/cases/library/hazard-two-slots.cpp).
Each such displacement places a distinct record at a matching slot.
The first displaced record without a protector can be released.

Resetting an association takes constant time. Retirement and slot
destruction trigger scans. The number of retained records is bounded
by the number of registered slots. Retirement needs no allocation.
An unprotected object can remain pending until a later scan. The
registry uses a linear search for protectors, so a sequence of slot
displacements can cost quadratic time in the number of slots.

## Read-copy update

The [default domain](../lib/c++/include/rcu) uses a thread-local reader
record. Its depth counts nested regions. Only the outermost lock adds
a record to the domain, and only the matching outermost unlock removes
it. The domain admits simultaneous readers.

[The implementation](../lib/c++/include/__cf/rcu_state) keeps two
independent lists in arrival order. One tracks active readers and
the other tracks callbacks from scheduling through return.
A wait attaches to the current last record of its list. When that
record closes before an earlier one, the wait moves to its predecessor.
Otherwise the wait completes. This avoids a wrapping sequence counter
and prevents newer arrivals from extending an existing wait.

* `rcu_synchronize` waits for earlier readers.
* `rcu_barrier` waits for earlier callbacks, including
  [callbacks currently executing](../tests/conformance/cases/library/rcu-running.cpp).

A retired object joins the pending list of the most recent reader.
The same predecessor rule moves the pending list when that reader
leaves. With no earlier reader the callback may run immediately.
Before invoking it, the implementation moves its completion record
to the executing thread's stack. This lets a callback delete the
object containing the original record without prematurely signaling
a barrier. Callers must avoid waiting on their own protection region
or acquiring a resource that a scheduled callback needs.

An intrusive object stores the task in its `rcu_obj_base`. Free
`rcu_retire` constructs a separately allocated task that owns the
moved deleter. If construction throws, nothing enters the domain.

## Verification

Run the focused checks with

~~~sh
make conformance TEST_FLAGS='--strict --filter "/(hazard-|rcu-)"'
python3 tests/run.py build/bin Source.test_safe_reclamation
~~~

[The native stress test](../tests/programs/reclamation.cpp) starts three
readers and replaces 4,096 immutable snapshots under each protocol.
Readers check a sequence number and its complement. The writer counts
destructions and periodically waits for grace periods and callback
completion. Separate tests exercise [cross-unit registration](../tests/conformance/cases/library/hazard-units.cpp)
and [cross-unit reader nesting](../tests/conformance/cases/library/rcu-units.cpp).
These checks sample schedules and make no guarantee of lock-free progress.
