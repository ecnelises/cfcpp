# C++ semantics roadmap

Prioritize the behavior of C++ programs in the three supported editions.
Keep the [engine and provider milestones](engine.md#roadmap-checkpoint)
as integration checks. The next unit of work is a specific language or
library requirement with a reproducible example.

## P0 · Establish the evidence

* [x] Keep header probes, clause labels, and strict VM results separate
  in the [inventory](../tests/conformance/README.md#standards-inventory).
  Its first [ten reviewed claims](../tests/conformance/requirements.toml)
  include ordinary templates, reference formation and a change in fold
  constraint ordering. A pass supports only the recorded observation.
* [x] Move cv, reference, array and pointer transformations to library
  templates. The [builtin audit](builtins.md) enforces the reviewed
  boundary. Keep layout, lifetime and temporary-binding queries visible.
* [ ] Add a reviewed requirement for each reproduced disagreement.
  Capture the smallest accepted case, rejection, boundary or edition
  change that will detect a regression. Record the compiler revision,
  target, SDK, library and draft separately in differential runs.
* [ ] Compare the same fixtures with Clang, GCC and [EDG](edg.md).
  Run a second comparison with the same headers where possible to
  distinguish frontend differences from differences between libraries.
  Track unavailable modes and tools explicitly.
* [ ] Add source and branch coverage by suite. Pin external revisions
  and map selected Clang SemaCXX, GCC and libc++ cases to requirements.
  Keep external expectations and licenses with the source.
* [ ] Compile small, pinned consumers of fmt, Catch2, range-v3 and
  nlohmann/json. Record the first failing stage and reduce each issue
  before expanding the input. Track self-compilation by translation unit
  and eventually compare stage outputs and test results.

## P0 · Improve frontend analysis

1. Share name search and track declaration identity. Ordinary object and
   type uses now share namespace traversal with overload lookup.
   [Dependent calls](standards.md#dependent-calls) preserve namespace
   function candidates from the definition context. Unqualified calls
   can add candidates through ADL. Qualified calls and function addresses
   use the original namespace overload set. Next, check non-dependent
   names in template bodies before their first instantiation.
2. Replace token replay in small steps, starting with the dependent
   type arguments of alias templates. Retain both the written form and
   its deduced type. Compare the selected specialization and failure site
   before switching each representation.
3. Give module imports, re-exports, generated declarations and ordinary
   source the same identity and visibility rules. Exercise changes to
   imported template definitions and failed reflection probes before
   reusing results across compilations.

The [frontend plan](SEMANTIC-ARCHITECTURE.md) describes the boundaries and
acceptance tests for these steps.

## P1 · Explain and replay

The [Worker overload example](worker.md#inspecting-an-overload-set)
exposes named call decisions through the same request as the
[specialization trace](future.md#comparing-specialization-decisions)
and [range lifetime trace](engine.md#range-for-lifetime-observation).
Next, record names excluded by lookup separately from rejected candidates.
Add conversion steps, constraint atoms, constant evaluation, layout
and unwinding. Compare proposal profiles by source range and declaration
identity. Event IDs belong to a single run. Keep traces opt-in. Test identical
diagnostics and execution with observations enabled and disabled.

Develop the [analysis VM](ANALYSIS-VM.md) from individual reproducible
executions toward bounded exploration. Keep unsupported analysis,
resource exhaustion and language violations distinct.

## P2 · Compare experimental wording

The [future dialect](future.md) already separates experimental runs from
standard-mode evidence. The registry is empty. For the first
implementation pin a revision, describe its applicable baseline and add
enabled, disabled and invalid-revision tests. Require equivalent profile
resolution through the CLI, request adapter, IR and replay. Then add
dependency and conflict checks, including competing revisions of the same
paper. A historical defect policy needs its own tested semantics before
it can be offered as resolved. Preserve the original request and the
effective profile for each comparison.
