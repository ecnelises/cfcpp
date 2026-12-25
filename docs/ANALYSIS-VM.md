# Analysis VM

The [checked VM](vm.md) executes typed CFIR. The [job protocol](protocol.md)
preserves source bytes, a resolved profile, execution settings, diagnostics
and observed results. Ordinary execution selects one deterministic path.
An optional analysis can record the decisions on this path, replay a
specific sequence or explore a bounded set of alternatives.

## Argument order model

The [argument-order example](../examples/argument-order.cpp) has a return
of 42 on the default path and a division by zero on another path. Follow
the [CLI example](protocol.md#argument-order-analysis) to replay either
path. A successful return on the first path leaves the second open.

* **Choice sites.** The `scalar-call-order/1` model covers ordinary calls
  with two to four scalar parameters passed by value. It evaluates the
  receiver and function designator first. Each parameter initialization,
  including any nested calls, remains a unit as required by
  [expr.call](https://timsong-cpp.github.io/cppwp/n4950/expr.call).
  Arguments keep their parameter positions when evaluation is reordered.
  Constructors and operator syntax are outside this model.
* **Validation.** [Lowering](../src/front/lower_expr.cpp) records argument
  intervals on live checked CFIR. The [validator](../src/ir/choices.cpp)
  checks for straight-line code and independent register definitions.
  Each nested interval fits inside one parameter of its parent. The
  ordinary CFIR verifier checks a copy with every argument list reversed.
  This reverses the relative order of each pair of parameters. Live
  observations add no guest instructions and are omitted from CFIR files.
* **Execution.** Each frame maps its logical instruction position to the
  original instruction. A nested decision is made only when its enclosing
  argument starts executing. A dynamic occurrence counter distinguishes
  repeated visits to one site. Recording follows source order. Replay
  validates the exact site, occurrence and arity at each decision.
  [Exploration](../src/engine/explore.cpp) advances the innermost remaining
  choice, discards the suffix and restarts the VM from the same inputs.
  The next path can visit entirely different sites.
* **Bounds.** A job allows 1–16 paths and records 1–64 decisions per
  path. At four parameters there are 24 orders, so a single exploration
  cannot try all of them. Replay accepts any valid order. The aggregate
  budget admits another path only if its full step allowance fits within
  100 million instructions and accumulated output is below 8 MiB. Each
  path retains the same individual limits. The [transport](protocol.md)
  also limits the size of the finished report.
* **Evidence.** `remaining_branches` counts pending alternative decisions
  along the current path. Their descendant path count is unknown.
  `unrecorded` counts later decisions taken in source order after the
  bound. `modeled_orders_exhausted` requires exploration, no pending
  alternatives or exhausted limits and no unclassified traps or missing
  models. A witnessed violation is a terminal outcome on that path.
  The top-level `evidence.exhaustive` remains false.
* **Exclusions.** A call may exceed the arity limit, use a variadic or
  unsupported parameter type, need temporary cleanup or emit code the
  validator cannot move. `excluded_sites` records the reason and execution
  count for the first 64 distinct excluded ordinary calls reached across
  paths. `unlisted_executions` counts additional executions outside that
  list. Each path reports its own total in `excluded_calls`. Only a call
  instruction the VM reaches is counted. Other kinds of unspecified
  behavior, including thread scheduling, are outside this search.

Run `make argument-order` to compare the VM with an independent
[enumerator](../tests/argument_order.py). It checks all ordered call
trees with two to six leaves, samples seven and eight leaves with a fixed
seed and replays one path per tree. The [protocol tests](../tests/protocol.py)
also exercise branching, bounds, invalid sequences and divergent traps.

## Thread schedules

Select `thread-schedules/1` for one checked execution model at a time.
The [example](../examples/thread-schedules.cpp) has two writers to one
atomic object. Either value can survive the join. See the
[protocol commands](protocol.md#thread-schedule-analysis) to save and
replay one of the observed schedules.

The [scheduler](../src/ir/vm_thread.cpp) considers the runnable guests
at creation, yield, sleep, wait, blocking join, worker finalization,
completion and the end of each time slice. A choice needs at least two
runnable guests. At creation the parent comes first. Otherwise the first
candidate is the next runnable guest after the current one in cyclic
thread ID order. The model starts a new slice after each selection.
A smaller quantum exposes more interleavings and can reach the decision
limit sooner. At a quantum of one, each checked instruction is still an
indivisible step. Calls implemented by the VM itself can do more work
inside that step.

Each path starts with a fresh [race detector](../src/ir/race.cpp).
After the first fork it records memory operations and a vector clock
for each guest. An epoch pairs a thread with its local clock value.

* A [new worker](https://timsong-cpp.github.io/cppwp/n4950/thread.thread.constr)
  inherits the parent's clock up to creation. A successful
  [join](https://timsong-cpp.github.io/cppwp/n4950/thread.thread.member)
  merges the completed worker's clock, including thread-local cleanup.
  Detach has no corresponding merge.
* An atomic read observes the last modification in this execution.
  For the bundled lock-free operations, `cfir-memory-orders/1` uses the
  [requested order](https://timsong-cpp.github.io/cppwp/n4950/atomics.order).
  A release publishes a clock. An acquiring read merges the publication it
  observed. A successful read-modify-write extends the previous release
  sequence, even when relaxed. A plain atomic store ends it. A failed
  compare-exchange only reads and uses its failure order.
* A [release fence](https://timsong-cpp.github.io/cppwp/n4950/atomics.fences)
  saves a clock for subsequent atomic writes. An acquire fence imports
  publications seen by earlier atomic reads. Two fences alone provide
  no such edge. A signal fence has no inter-thread effect.
* For ordinary and atomic accesses the detector retains the latest read
  and write of each kind per thread and byte. It checks loads, stores,
  bit-fields, copies, fills and atomic operations. The live CFIR carries
  [adjacent bit-field](https://timsong-cpp.github.io/cppwp/n5050/intro.memory)
  groups across allocation units. A zero-width field ends a group.
  A conflicting access by another thread with an epoch beyond the
  current clock entry is a [race](https://timsong-cpp.github.io/cppwp/n4950/intro.races)
  when at least one access writes and at least one is non-atomic.
  `E.vm.ub.data-race` terminates that path and identifies both accesses.
* Runtime byte reads, writes and copies use the guest call site. This
  covers memory functions such as `memmove`, the bytes actually examined
  by `strlen` (including the terminator) and guest buffers reached through
  the same helpers. A blocked join's result store belongs to the joining
  thread after synchronization with the child.
* [Lifetime transitions](https://timsong-cpp.github.io/cppwp/n5050/intro.races#2)
  from placement new, explicit lifetime operations, destruction and
  release of storage participate as conflicting writes. Two placement
  constructions can race without writing any bits. The checker applies
  [CWG 1953](https://cplusplus.github.io/CWG/issues/1953.html) to earlier
  editions as well. Use the [historical setting](future.md#historical-race-wording)
  to compare the earlier wording with the same schedule.

The detector caps each path at 128 distinct thread IDs, 32,768 tracked
bytes, 65,536 history entries, 4,096 atomic addresses and 4,194,304
comparisons. These counts include private storage observed during the
run. Reaching a cap stops detection for the rest of that path. The VM
can continue execution within its usual limits. An unfinished worker
at a normal return also makes the analysis incomplete.

This model uses one modification order per interleaving. It treats
consume as acquire and observes any stronger locking used by library
fallbacks. Results cover instrumented checked CFIR accesses. They omit
other weak-memory outcomes, runtime state outside guest storage, direct
provider operations that bypass the byte helpers, uninstrumented implicit
lifetime transitions and competing argument orders.
A clean path alone establishes no race-freedom guarantee.
[Scheduling tests](../tests/scheduling.py) compare replay, three-way
choices, synchronization, overlapping accesses and resource bounds through
both the CLI and the C interface.

## Implicit object sets

[Array activation](../src/ir/vm_union.cpp) by a direct assignment to a
qualifying union member can start a set of implicit-lifetime objects.
See [C++20](https://timsong-cpp.github.io/cppwp/n4861/intro.object),
[C++23](https://timsong-cpp.github.io/cppwp/n4950/basic.memobj) and
[C++26](https://timsong-cpp.github.io/cppwp/n5050/basic.memobj#13).
When multiple admissible sets exist the selection is unspecified.
A trap under a proposed set can exclude that interpretation. One failed
interpretation alone does not justify diagnosing the program for every set.

The [object model in the protocol](protocol.md#implicit-object-analysis)
varies scalar element lifetimes at the switch to an array member, and
also explores binary implicit-creation choices for allocations
(`malloc`, `__cf_new`, `__cf_new_array`) and raw byte copies (`memcpy`,
`memmove`). No values are initialized by the choice. It records the VM's
ordinary policy first. Each alternative starts with a fresh VM. The rest
of the path can visit different choices. The scheduler and argument
order stay fixed. Explicit `start_lifetime`, constant evaluation and
assignments to the active member use the ordinary execution policy.

* More than five union array elements, or an allocation/byte copy larger
  than 64 bytes, increments `creation.oversize` and reports
  `element-bound`. A multidimensional array or a non-scalar element
  increments `creation.unsupported` and reports `element-type`.
* A bound or unmodeled switch prevents `modeled_orders_exhausted`.
  Exhaustion refers only to these candidate sets. Other implicit
  creation operations outside union array switches, bounded allocations
  and raw byte copies remain outside this search.
* The [tests](../tests/object_sets.py) check alternative paths through
  later indirect writes, erroneous reads, repeated switches, `malloc`
  and `memcpy` combinations, oversize exclusions, replay mismatches and
  selection of the corresponding lifetime log.

## Extend single-execution evidence

Use the [range initializer example](engine.md#range-for-lifetime-observation)
as the initial acceptance test. For C++20 and C++23 the cleanup decisions
differ. A trace links the scheduled cleanup to a VM event, and replay
checks the result. [Exception events](engine.md#exception-propagation-and-unwinding)
connect a throw to destructor calls, handler activation, propagation and
final release. The checked compiler annotates existing CFIR operations
so that enabling the log preserves step counts and scheduling points.
[Tests](../tests/unwinding.py) compare the same program with tracing
disabled and with a zero-event budget. Extend these links to other
temporaries and normal destructor exits.

Keep these identities separate when extending storage checks.

| Identity | Example of a change to test |
|---|---|
| Allocation | A new allocation reuses the address of freed storage |
| Object incarnation | Placement construction starts another lifetime in the same storage |
| Subobject | A union changes its active member or an array element starts its lifetime |
| Pointer | A retained pointer refers to the old object while another is obtained through reinitialization or laundering |

Pair each example with a positive control and a failing access. Share
storage transitions between constant evaluation and ordinary execution.
Record which evaluation rule rejects an operation that would run normally.
Test constructor failure, partial construction, reverse destruction,
catch and rethrow. Use the [CFIR verifier](verification.md) to check that
lowering and optimization preserve the modeled effects.

## Report separate conclusions

* Translation has its own verdict. When checking a rule with no required
  diagnostic, retain the evidence and scope of the check separately from
  compiler acceptance. Record missing translation units explicitly.
* Execution can return or trap. The current protocol identifies modeled
  undefined and erroneous behavior through diagnostic codes. Add the
  rule, operation and object history that justify a classification.
* Record implementation choices with the profile. Give unspecified choices
  their own sites and lists of permitted alternatives. A trace of one
  selected alternative leaves the others unexplored.
* Report analysis coverage separately. Distinguish a witnessed violation,
  a potential violation and an incomplete analysis. A budget limit, a
  missing runtime model or a solver timeout leaves a question open.

## Extend the search

1. Minimize decision sequences that reproduce a failure. Explore candidate
   object creations in isolation so unsuccessful interpretations cannot
   mutate sibling paths.
2. Extend scheduling checks to additional runtime memory effects and
   weak-memory outcomes. Only merge states after accounting for storage,
   lifetimes, provenance, pending cleanups, clocks and thread state.
3. Compare abstract or symbolic results with concrete replay and the
   existing verifier. State exactly which CFIR operations and bounds each
   result covers before reporting an exhaustive result.
