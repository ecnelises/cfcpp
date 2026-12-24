# Shared ownership

A [shared pointer](../lib/c++/include/__cf/shared_ptr) carries a stored
address and a control block. Aliasing constructors can change the
stored address without affecting the object that gets destroyed.
A pointer can own a control block even if its stored address is null.

The [control block](../lib/c++/include/__cf/shared_control) holds atomic
strong and weak counts. A nonzero strong count contributes one weak
reference. Promotion increments a nonzero strong count by
compare-exchange. When the last owner releases the object, the block
disposes of the object before dropping its own weak reference. This
order keeps the block alive during destruction of the weak observer
in `enable_shared_from_this`. Remaining observers retain the block
until the last weak reference goes away.

## Construction and constant evaluation

For [array construction](../lib/c++/include/__cf/allocated_control),
the native implementation rounds up the space for the elements to a
multiple of the control block size. The block is aligned for the element
type. A single allocation holds both parts. The block counts constructed
leaf elements across all dimensions. A throwing copy in the middle of
a row [unwinds the initialized prefix](../tests/conformance/cases/library/shared-constexpr-rollback.cpp)
in reverse order.

In C++26, creation, ownership transfer, observation, destruction and
the permitted pointer casts can participate in a constant expression.
For arrays, the evaluator needs a typed pointer to the outer array
elements. It uses a second allocation with a rebound allocator, even
for zero elements, to satisfy the non-null result postcondition of
[shared creation](https://timsong-cpp.github.io/cppwp/n5050/util.smartptr.shared.create).
The evaluator traverses subarrays within their own bounds. A control
block and all associated allocations must be released before evaluation
finishes.

## Atomic publication

The [atomic specializations](../lib/c++/include/__cf/atomic_smart)
serialize each snapshot with the [address-based locks](synchronization.md)
used by atomic records. They report that they are not lock-free. The
smart pointer operations also cover C++20 and C++23 free functions on
`shared_ptr`. The free functions are absent in C++26.

Comparison and waiting test both the stored address and the owner.
This distinguishes [two owners of one address](../tests/conformance/cases/library/atomic-smart-owner.cpp),
[two addresses with one owner](../tests/conformance/cases/library/atomic-smart-alias.cpp)
and [expired observers](../tests/conformance/cases/library/atomic-smart-expired.cpp).
A load increments the reference count under the lock. An exchange
swaps the displaced pointer into a parameter and releases the lock
before destroying the parameter. A failed compare-exchange acquires
the observed reference under the lock and then replaces the caller's
expected value. In either case a [user deleter](../tests/conformance/cases/library/atomic-smart-reentrant.cpp)
can call back into the same atomic object.

[The concurrent test](../tests/programs/atomic_smart.cpp) uses four
writers, each publishing 2,048 successful updates. The test also
promotes weak snapshots while other threads replace their strong
owners. It checks each snapshot's two fields and compares creation
and destruction counts after joining the writers.
