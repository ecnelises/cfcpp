# Analysis VM plan

The [checked VM](vm.md) already executes typed CFIR. The [job protocol](protocol.md)
preserves source bytes, a resolved profile, execution settings, diagnostics
and observed results. A successful run describes one path through the model.
The steps below extend the evidence available for that path and eventually
allow comparisons between paths.

## First make a single execution explainable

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

## Introduce choices incrementally

1. Begin with one expression whose permitted evaluation orders yield
   different defined results. Give each dynamic occurrence a source
   anchor, occurrence index and ordered alternatives. Preserve the
   chosen alternative with the same project and tool configuration.
2. Replay a supplied choice sequence. Reject a missing, extra or
   incompatible choice at its first divergence. Preserve the shortest
   reproducing sequence for a failure.
3. Explore a bounded number of alternatives. Report paths visited,
   remaining branches and exhausted limits. Verify that a bound of one
   agrees with ordinary execution. Keep speculative object creation
   isolated so unsuccessful interpretations cannot mutate siblings.
4. Add scheduling choices and check happens-before evidence on small
   contested and synchronized examples. Only merge states after accounting
   for storage, lifetimes, provenance, pending cleanups and thread state.
5. Compare abstract or symbolic results with concrete replay and the
   existing verifier. State exactly which CFIR operations and bounds each
   result covers before reporting an exhaustive result.
