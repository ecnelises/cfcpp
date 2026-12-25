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

## Extend single-execution evidence

Use the [range initializer example](engine.md#range-for-lifetime-observation)
as the initial acceptance test. For C++20 and C++23 the cleanup decisions
differ. A trace links the scheduled cleanup to a VM event, and replay
checks the result. Extend that causal link to other temporaries, exceptional
exits and destructors. Check the same program with tracing disabled and
with a zero-event budget.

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
2. Add scheduling choices and check happens-before evidence on small
   contested and synchronized examples. Only merge states after accounting
   for storage, lifetimes, provenance, pending cleanups and thread state.
3. Compare abstract or symbolic results with concrete replay and the
   existing verifier. State exactly which CFIR operations and bounds each
   result covers before reporting an exhaustive result.
