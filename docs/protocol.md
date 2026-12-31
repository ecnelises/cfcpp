# Checked jobs and replay

Send one [request](schemas/request-1.json) as UTF-8 JSON. The driver reads a file or standard input and writes one [result](schemas/result-1.json) to standard output. The C binding uses the same adapter over the [C++ engine](engine.md).

```sh
make -j4 protocol
printf '%s\n' '{"schema":"cfcpp.request/1","operation":"capabilities"}' |
  build/bin/cfcpp --request
build/bin/cfcpp --request examples/requests/range-23.json >build/result.json
build/bin/cfcpp --replay build/result.json
```

The [example](../examples/requests/range-23.json) returns `"0"`. Change the edition to `c++20` and the draft to `n4861` to see `"1"`. Inspect `lifetime.events` for the cleanup selected for `G{}`, then compare the order of `lifetime.end` and `return.read`. The events describe a single execution. Tracing is optional.

## Pack a local project

The [request builder](../scripts/request.py) takes translation units in compilation order. It preserves original bytes, including CRLF and binary data. Run it from the project root.

```sh
python3 scripts/request.py --stdlib examples/records.cpp >build/records-job.json
build/bin/cfcpp --request build/records-job.json >build/records-result.json
build/bin/cfcpp --replay build/records-result.json >build/records-replay.json
python3 scripts/request.py --std c++20 --trace-lifetime examples/range-lifetime.cpp |
  build/bin/cfcpp --request
```

Add each header, module image or embedded file with `--file path`.
The project uses these search lists in order for angle includes,
header units and `__has_include`. Quoted includes first try the
directory of the including file.

| Request field | Builder option | Search position |
| --- | --- | --- |
| `include` | `-I dir` | User headers |
| `system_include` | `-isystem dir` | System headers before target resources |
| `resources` | `--stdlib` | Target C++ and runtime headers |
| `after_include` | `-idirafter dir` | System headers after target resources |

The search lists and `--module-path` specify where to look within the
snapshot. Paths are relative to the working directory. The builder
rejects absolute names, parent components, duplicate files and symlinks
outside the project. With `--stdlib` it includes the target headers
and `drafts.json` from this checkout. No host SDK files are inferred.
Use `--check` to skip execution.

## Operations

* `capabilities` lists operations, profiles, observations, version and size limits.
* `profile.resolve` expands aliases and checks draft, target, execution and proposal selections. Defaults are C++23, the LP64 checked VM and the implementation's defect resolutions. `as-written` adds an explicit unresolved deviation. A `future` request can also set `profile.resolutions` to a list of [dated issue IDs](future.md#dated-issue-resolutions). The resolved profile records canonical IDs. An `as-written` request cannot include an explicit resolution. The registry is available as `capabilities.experiments`. Coverage is partial.
* `check` takes a project with ordered roots and up to 4,096 files. Each relative path has either `utf8` or `hex` content. Include search paths, module paths, standard headers and library resources all refer to this snapshot. See [project layout](engine.md#inputs). The guest starts with its own filesystem.
* `run` also accepts an entry (default `main`), raw integer arguments as decimal strings, a 32-bit decimal seed for `rand` (default `"1"`) and either `stdin_utf8` or `stdin_hex`. Request `"lifetime"` in `observe` to collect [object, exception and range events](engine.md#object-lifetime-observation). Diagnostics and the outcome are always included.

Each supplied ID is a string of at most 128 UTF-8 bytes. Unknown fields, invalid limits and unsupported observations fail the job. The schema describes the JSON structure. The engine also checks byte lengths, normalized paths, numeric ranges and consistency between fields.

## Interpreting a result

A successful `--request` invocation means a result was delivered. Inspect the fields independently.

| Field | Meaning |
|---|---|
| `job` | `completed`, `cancelled`, `limit` or `failed`. Invalid requests fail. Cancellation includes the stage. |
| `translation.status` | `accepted` or `rejected`. A rejected source can be a completed job. |
| `execution.status` | `returned` or `trapped`. A VM limit is also visible in `job` and diagnostics. |
| `execution.behavior` | `undefined` or `erroneous` for a VM diagnostic in that category. An absent field makes no claim that all behavior is defined. |
| `execution.return` | CFIR type and a decimal integer string or exact floating-point bits in hexadecimal. Void has only a type. |
| `execution.steps` | Decimal string. Each output stream uses a UTF-8 string when valid and hex otherwise, preserving NULs. |
| `diagnostics` | Codes, severity, message, locations and any related notes. See [source spans](engine.md#source-locations-and-cancellation). |
| `diagnostics[].behavior` | `ill-formed-no-diagnostic-required` for a detected [conflict between definitions](SEMANTIC-ARCHITECTURE.md#compare-definitions-across-source-units). See the related note for the previous source site. |
| `overloads` | Optional [named call observations](#overload-observations) with candidate source ranges and rejection reasons. |
| `specializations` | Optional [template selection log](future.md#comparing-specialization-decisions) on accepted and rejected translations. |
| `semantics` | Optional [semantic events](#semantic-observations) for lookup, templates, constraints, reflection, constant evaluation and implicit conversions. |
| `lifetime` | Optional [object transitions](engine.md#object-lifetime-observation), [unwinding](engine.md#exception-propagation-and-unwinding) and range-for cleanup observations. |
| `analysis` | Optional [argument orders](#argument-order-analysis), [implicit object sets](#implicit-object-analysis) or [thread schedules](#thread-schedule-analysis) with an execution per observed path. |
| `evidence` | Number of observed paths and the trace truncation flag. No exhaustive claim. |

The manifest embeds the **entire request, including sources and stdin**. Treat a saved result as private project data. It records the resolved profile, provider, Git revision at build time, resource path, limits, fixed UTC clock, zero epoch, unavailable entropy, entry and seed. The Git revision falls back to `unknown` outside a checkout and does not identify local edits or host libraries.

`--replay` takes a saved result containing a check or run manifest. It checks format, provider and revision, runs the recorded input again and compares the complete JSON values, ignoring key order and whitespace. A match prints the regenerated result. Missing manifests, version differences or changed observations exit nonzero. Only replay trusted inputs. To try a different revision or edit the profile, submit `manifest.request` as a new job.

## Argument order analysis

A run can request `"analysis": {"mode":"explore", "max_paths":4}`.
[The example](../examples/argument-order.cpp) returns 42 in the default
order. Its alternative order reaches a division by zero.

~~~sh
python3 scripts/request.py --explore 4 examples/argument-order.cpp |
  build/bin/cfcpp --request >build/orders.json
python3 -c 'import json
r = json.load(open("build/orders.json"))
print(json.dumps(r["analysis"]["paths"][1]["choices"]))' >build/right.json
python3 scripts/request.py --replay-choices build/right.json examples/argument-order.cpp |
  build/bin/cfcpp --request
build/bin/cfcpp --replay build/orders.json
~~~

The first replay supplies one exact decision sequence. The last command
reruns the entire stored job and compares the result. For a single
ordinary run with recorded choices, use `--record-choices`.

| Mode | Inputs and effect |
|---|---|
| `record` | Record the default source-order path |
| `explore` | Set `max_paths` from 1 to 16, default 1. Visit permutations in lexicographic order at each occurrence |
| `replay` | Supply `choices` in execution order. Each object has a `site` string, a positive `occurrence` at that site and an `order` |

For two arguments, `order` is `left-first` or `right-first`. For three
or four, it is a permutation of one-based argument positions. For
example, `[3,1,2]` evaluates the third argument first, then the first
and second. Each site lists all alternatives. A path can visit nested
calls in a different order from that of the previous path.

All modes accept `max_choices` from 1 to 64, default 64. Past the
bound, recording and exploration use the ordinary order and increment
`unrecorded`. Replay requires a complete sequence. A missing, unused
or mismatched decision gives `E.analysis.replay`. IDs are meaningful
only for the same job, compiler and inputs.

The `cfcpp.analysis/1` result records sites, decisions, per-path
executions, assessments and diagnostics. The top-level `execution`,
execution diagnostics and lifetime log refer to the first path for
argument orders and thread schedules.
Inspect later paths even when the job completed and that first path
returned normally. Consult [model limits](ANALYSIS-VM.md) before
interpreting `modeled_orders_exhausted`. Inspect `excluded_sites`,
`unlisted_executions` and each path’s `excluded_calls` count as well.

## Implicit object analysis

Use `analysis.model` equal to `implicit-objects/1` to explore a specific
question about [implicit creation](https://timsong-cpp.github.io/cppwp/n5050/basic.memobj#13).
When assignment switches a union to an array member, which scalar
elements started their lifetimes?

~~~sh
python3 scripts/request.py --std c++26 --implicit-objects --explore 2 examples/implicit-objects.cpp |
  build/bin/cfcpp --request >build/objects.json
build/bin/cfcpp --replay build/objects.json
~~~

In [this example](../examples/implicit-objects.cpp) an assignment starts
the array. A later write goes through a pointer. It requires the second
element to be alive already.

| Zero-based path | `created` | What happens under the C++26 VM policy |
|---|---|---|
| 0 | `[0]` | The indirect write traps with `E.vm.ub.lifetime` |
| 1 | `[0,1]` | Both elements are live and the program returns 42 |

`analysis.interpretations.selected_path` indexes the first path that
returned normally, or path zero if none returned. The top-level
execution, diagnostics and lifetime log all come from that path.
`returned`, `undefined`, `erroneous` and `other` count individual
interpretations. A `rejected-candidate` or `erroneous-candidate` retains
the diagnostic for that hypothetical execution. These assessments do
not contribute to `witnessed_violations`. A successful candidate alone
does not establish that all behavior of the program is well-defined.

The model uses the same `record`, `replay`, `explore` modes and bounds as
argument orders. A choice identifies the union member, chronological
occurrence, VM step, thread, element type, element count and zero-based
`assigned` element. `created` is an increasing list of zero-based indices
including that element. `creation.locations` records the sites in choice
order. Use `--implicit-objects --replay-choices FILE` with one path's
`choices` array to repeat just that interpretation.

For a one-dimensional array of two to five scalar elements there are
2^(N−1) sets. C++20 and C++23 visit the full set first. C++26 starts
with just the assigned element. The remaining sets follow descending
or ascending bit-mask order respectively. Allocations (`malloc`,
`__cf_new`, `__cf_new_array`) and raw byte copies (`memcpy`, `memmove`)
up to 64 bytes emit an optional `"operation"` field (`"allocation"` or
`"byte-copy"`, omitted for union arrays) with `elements: 1`,
`assigned: 0`, and `created` equal to `[0]` or `[]`. Larger allocations
and byte copies increment `creation.oversize` and report
`element-bound`. See the
[scope and exclusions](ANALYSIS-VM.md#implicit-object-sets).

## Thread schedule analysis

For a run, set `analysis.model` to `thread-schedules/1`. The default model
is `scalar-call-order/1`. Both use the same modes and path, choice and
aggregate limits. Scheduling also accepts `quantum`, a slice of 1–4096
checked instructions, default 256. These commands explore four paths
through the [atomic writer example](../examples/thread-schedules.cpp)
and replay the second path.

~~~sh
python3 scripts/request.py --stdlib --thread-schedules --quantum 4096 \
  --explore 4 examples/thread-schedules.cpp |
  build/bin/cfcpp --request >build/schedules.json
python3 -c 'import json
r = json.load(open("build/schedules.json"))
p = r["analysis"]["paths"][1]
assert p["unrecorded"] == "0"
print(json.dumps(p["choices"]))' >build/second.json
python3 scripts/request.py --stdlib --thread-schedules --quantum 4096 \
  --replay-choices build/second.json examples/thread-schedules.cpp |
  build/bin/cfcpp --request >build/replayed.json
~~~

For each decision, `site` names the scheduling event and `occurrence` is
the one-based choice number on this path. Replay checks the previous
guest `from`, instruction count `step`, ordered `runnable` IDs and selected
`thread`. Only fully recorded paths can be replayed. A schedule with one
runnable guest needs no decision. The first candidate is the default for
recording and for choices beyond the bound.

Inspect each path's `scheduling` object. Its `switch_locations` correspond
to the choices. It counts created and finished workers and tracked memory
operations. A `race` gives both source locations, thread IDs, steps,
operations, addresses, byte counts, access epochs, the first overlapping
byte and the clock value visible to the second thread. Address and epoch
fields are decimal strings. A service access also identifies the
`service` at the guest call site. The optional `lifetime` field
distinguishes `begin` from `end`. Both set `write` for conflict
detection, even when the representation stays unchanged.

The profile and thread analysis both identify the selected
[conflict rule](future.md#historical-race-wording) in `conflict_rule`.
The analysis also returns `lifetime_conflicts` as a boolean. Request
`profile.defect_policy` set to `as-written` to compare earlier wording
or set `AnalysisOptions::draft_conflicts` in C++. This comparison only
changes the race detector's conflict test.
A `limit` is also listed in `limits_hit` even
when the guest returned successfully. The [model and bounds](ANALYSIS-VM.md#thread-schedules)
explain what `modeled_orders_exhausted` covers.

## Overload observations

Use the same `check` or `run` request with `"observe": ["overloads"]`.
Optionally set `"overload_name": "pick"` to filter by the resolved
call name or its unqualified spelling before consuming the event budget.
Omitting the filter records all observed named calls. A request can
also observe specializations. The [Wasm example](../examples/overloads.mjs)
groups the events and extracts the original source from the request.

`result.overloads` has format `cfcpp.overloads/1`. Event IDs start at 1
and are local to this log. Group by `attempt`, since nested and tentative
queries may interleave. Keep the request and log together when comparing
editions. Repeated calls to the same overload can have different outcomes.

| Kind | Fields for a viewer |
|---|---|
| `overload.begin` | `id`, call `location`, `name`, argument type names in `arguments`, and an `object` flag |
| `lookup.excluded` | A declaration or using-declaration too late for definition-time lookup. `entity_id`, `path`, `search`, `reason`, `definition_epoch`, `visible_from`, declaration `location` and optional `introduced_at` describe the exclusion. |
| `overload.candidate` | `attempt` links to the begin event. `location` identifies the declaration. `start` and `end` locate its source when available. Formed functions include parameter types, `variadic`, `deleted`, `defined` and `added_by_adl`. |
| `overload.end` | `attempt` and `outcome`. For `selected` or `deleted`, `selected` identifies the winning candidate event. Other outcomes are `no-match`, `ambiguous` and `not-found`. |

Read candidate source from the half-open byte range
`[start.span.begin, end.span.end)` when both spans identify the same
physical file. For a forward declaration the compiler can later fill
in the definition range while retaining the original `location`.
Check `defined` before presenting an ordinary declaration as a body.
Use the individual locations for macro expansions or unavailable ranges.

* `rejected` records the first failed check, including `deduction`,
  `substitution`, `constraints`, arity, object binding or
  `argument-conversion` with a zero-based `argument`. Failed substitution
  may carry a `diagnostic`. A rejected template can lack a formed signature.
* `worse` records the comparison that favored the winner, such as
  `conversion-sequence`, `non-template-preferred`, `template-order` or
  `constraint-order`. Integer `ranks` are implementation details.
  The implicit object, when present, occupies the first slot.
* `viable` on an ambiguous call means the candidate passed viability.
  `selected` can still lead to a deleted-function or access diagnostic.

These observations cover named calls reaching the frontend call resolver.
An exclusion describes one search. A later ordinary declaration can
still participate through argument-dependent lookup. Count only
`overload.candidate` events as participating candidates. The log omits
other paths, unused functions, implicit constructors, operator rewrites
and address selection. Input diagnostics
or `limits.trace_events` can interrupt an attempt. Check `truncated` before
interpreting missing rows. C++ clients attach an `OverloadTrace` through
`CompileRequest::overloads`. No frontend pointer escapes the request.

## Template specialization observations

Include `"specializations"` in `observe` for a check or run. C++ clients
can attach a `cf::SpecializationTrace` to `CompileRequest::specializations`.
Each compilation resets its log. The `cfcpp.specializations/1` result
carries the standard, draft, experimental profile when applicable,
`truncated` flag and ordered events. An event's `id` starts at one.
The request adapter annotates available source sites with byte and editor spans.

| Kind | Evidence |
|---|---|
| `specialization.begin` | A class or variable template with specialization candidates, its displayed instance and the query location |
| `specialization.candidate` | The candidate declaration, its `attempt` pointing to the begin event, and `pattern-mismatch`, `binding-failed`, `substitution-failed`, `constraints-unsatisfied` or `viable` |
| `specialization.end` | The same `attempt` and the selected declaration for `primary`, `partial` or `explicit`. An `ambiguous` decision has no winner. |

A failed deferred substitution can carry a `reason` with its original
diagnostic code, message and location. The optional `last_substitution`
records a deferred alias check, its argument types and location, and
whether `dependent-type` substitution or `token-replay` ran. For nested
alias and class template-ids, `expansions` lists applications in entry order with
definition and use sites, explicit argument count and resulting type when
formed. A use of typed defaults records an expansion even on a single
call. Its `defaults` list gives each omitted argument's one-based
`position`, source `location` and one of `type`, `value` or `failed: true`.
An integer `value` is a signed decimal string. For
[a failing default](../tests/conformance/cases/templates/dependent-value-discard-default.cpp)
the preceding arguments remain visible, including the zero that made
the division invalid. At most 64 default arguments are retained per check.
The `defaults_truncated` flag marks further omissions.
The first 64 calls are retained per check. An `expansions_truncated` flag
marks a longer chain. Evaluation continues beyond the reporting limit.

The frontend records what it actually checked, including tentative
queries. It does not force cached
instances to run again. An error or a trace limit can interrupt a
decision. The display name is compiler-specific. This trace omits
function overloads and the individual steps of constraint evaluation.

## Semantic observations

Include `"semantics"` in `observe` for check or run. The
[example](../examples/instantiations.cpp) calls a template before its
definition and tests a constraint with a failed requirement.

```sh
python3 scripts/request.py --trace-semantics examples/instantiations.cpp \
  | build/bin/cfcpp --request
```

`cfcpp.semantics/1` assigns event IDs starting at one in entry order.
`parent` points to an enclosing operation. When an event identifies
an entity, `entity_id` gives its first event and `previous` links to
the most recent earlier observation of it. Use these links within one
response. Equal instance text can refer to different source units.
`declaration_id` identifies a recorded declaration within a unit.
`location`, `declaration` and `definition` distinguish the use, the
declaration and the defining source when available. Epochs describe
the declaration sequence at definition and at instantiation.

| Event | Evidence |
| --- | --- |
| `lookup.declarator` | Lookup mode for a function specialization or instantiation, qualifying syntax, paths and candidates excluded before deduction. The first 32 paths and exclusions are retained with full counts. |
| `template.class.name`, `template.class.complete`, `template.member.complete` | Pending and cached types, deferred completion and the selected primary, partial or explicit specialization |
| `template.function`, `template.body`, `template.rebind` | Signature requests, body demand and the definition that resumes pending work |
| `template.alias`, `template.variable` | Substitution and reuse of a bound template-id |
| `constraint.check`, `constraint.atom`, `constraint.requires`, `constraint.concept` | Satisfaction, failed substitution and concept cache hits |
| `constraint.all`, `constraint.any` | Evaluation of a conjunction or disjunction and the count of skipped operands |
| `constraint.order` | Subsumption in both directions when both comparisons are available |
| `reflection.substitute` | Query name, argument count, binding path and the result of a substitution or probe |
| `reflection.inject`, `reflection.publish` | Staged definition, publication, member count, size and alignment |
| `layout.class` | Completed class, union or closure layout, its origin, size, alignment and subobject positions |
| `constant.evaluate`, `constant.block` | Required evaluation or speculative probe, method, scalar bits or a symbolic address, and calls reached by the VM |
| `constant.initialize`, `constant.binding` | Object type, initialized storage and relocations or the live binding of a local pointer or reference |
| `constant.message` | Code units copied for a computed static assertion message and the cleanup needed to validate it |
| `conversion.implicit` | Source category, target type, context, conversion steps and success or failure |

A `template.class.complete` event records `class_method` when completion
starts. The [forward declaration example](../examples/instantiations.cpp)
first names `Cell<int>`, then completes it with `dependent-type` after
the definition appears. This path records `field_count` before substituting
the fields, even if one fails. Other definitions use `token-replay`.
A deferred class has no selected completion method yet.

In the [layout example](../examples/layout.cpp), the empty base and the
first member share an address. Each `layout.class` event describes the
target layout at completion. `layout_origin` distinguishes ordinary
definitions, lambdas, reflection publication and declaration-only
imports. Use `entity_id` to follow a template specialization or a
reflected type into its layout. A failed injection cannot publish
a layout.

`slot_count` includes base subobjects, unnamed bit-fields, members and
captures. `slots` retains the first 32 in construction and declaration
order. Each entry gives a byte offset, alignment and extent. Extents
can overlap. A virtual base has a separate `link_offset` and a base
subobject uses the class's embedded size. `bit_shift` locates a field in
its allocation unit. `bit_width` can exceed `value_bits`. Consecutive
nonzero bit-fields in a struct share a `bit_group`, numbered by the
one-based position of its first entry. A zero-width field has no group
and separates the neighboring groups. These choices describe the
compiler's target layout and do not prescribe a portable ABI.

Try the [constant evaluation example](../examples/evaluation.cpp) to see
the constructor of `Total` and a recursive call to `sum`. The event for
`answer` reports `method: vm`. A scalar folded without lowering uses
`fold`. A static image built directly uses `data`. An operand rejected
before evaluation uses `type-check`. Optional probes have `required: false`
and are tentative. The log omits opportunistic probes that only fold
already known values. A probe with outcome `not-constant` need not cause
a diagnostic.

When a constant evaluation reaches the VM, `vm_dependencies` describes
how the evaluator assembled the program. With `direct`, the entry and
its reachable function bodies form a closed set without static data.
Recursion reuses the same definition. With `translation-unit`, the
evaluator prepares the wider linkage environment, including static
objects and exception support. This covers indirect calls, function
addresses, deferred definitions and active reflection. Both paths use
the same checked VM and execution limits.

A VM evaluation records `vm_steps`, `max_depth`, `call_count` and the
first 32 entries in `calls`. Each entry has a CFIR function name, call
site, depth and entry step. A frame that returned has a `return_step`.
Depth one counts a call from the evaluator's synthetic entry point.
Runtime services and the synthetic entry point are excluded. Compare
`call_count` with the length of `calls` to detect omitted entries.
This bound is independent of `limits.trace_events`.
When the evaluator observes exception propagation, `exception_trace`
holds a separate [lifetime log](engine.md#exception-propagation-and-unwinding)
for that evaluation. Its first 32 exception events have local IDs and
step numbers. Inspect its own `truncated` flag for overflow. This field
requires only `semantics`. Runtime events belong to the outer `lifetime` log.

`result_bits` is an unsigned decimal string preserving the scalar's
target bits. An address with a relocation uses a `symbol` and signed
decimal `addend`. Neither form exposes a host address. The
[block evaluation](https://timsong-cpp.github.io/cppwp/n5050/dcl.pre)
is the parent of reflection injection and publication events.
If evaluation fails, `reason` retains the original failure even if a
surrounding declaration reports a different diagnostic.

Use the [conversion example](../examples/conversions.cpp) in the same
command to follow a user-defined conversion and a promotion. Each
`conversion.implicit` event describes a request to convert an expression.
`source_category` distinguishes lvalues, xvalues, prvalues, braced lists
and unresolved overload sets. The last two can lack a `source_type`.
`target_type` includes any reference. `contextual_bool` marks a boolean
context such as an `if` condition. Scalar `initialization` can indicate
`direct`, `direct-list` or `copy-list`. A `null-to-bool` step names the
special initialization rule. `unevaluated` describes the enclosing
operand. `folded` marks a literal folded by the conversion.

Follow `steps` in order. Each step has a `kind` and a clause in `rule`.
A selected function can supply `function` and `declaration`. A base
adjustment gives its byte `offset`. Follow `parent` to associate the
promotion of a conversion function's result with the original request.
A failed request keeps the steps reached before its diagnostic.
Nested requests can succeed even when their parent fails.

The log covers conversions applied through the frontend converter. It
omits explicit casts themselves, requests for the same type, loads
introduced only during lowering and rank queries for candidate viability.
Use the overload log for the candidate comparison. A conversion in a
tentative context can be discarded along with its enclosing probe.
When the parser abandons a parenthesized type-id, events from that
interpretation have `tentative: true`. A subsequent expression can
reuse the same specialization and point to the earlier event.

On a `template.function` event, `bindings` reports the first 32 bound
parameters in declaration order. `binding_count` includes later
parameters. A failed attempt can bind just a prefix. Each record gives
the zero-based `position`, `parameter` name and `kind` of parameter,
which can be `type`, `value` or `template`. The `origin` distinguishes
`explicit`, `deduced`, `default` and `pack` arguments. The first three
include the canonical `argument` from the specialization key. A default
also records `default_site`. A pack records `elements` and
`explicit_elements` instead of listing every element. A cached request
has its own bindings. For example, `f(0)` and `f<int>(0)` can have the
same `entity_id` and different origins for their first argument.

When deduction fails, `template.function` can record a `rejection` of
`too-few-arguments`, `too-many-arguments`, `deduction` or `constraints`.
A mismatched argument count can exclude a template before constraint
evaluation. The overload log gives the same rejection for that candidate.
A targetless address or a reflection query has no call argument list.

A reflection query points to the caller of the library wrapper when
available. `binding` describes how the arguments reached the template.
`types` means only type identities were supplied, including an empty list.
`arguments` includes at least one resolved constant, declaration or
template. `syntax` uses splice-based substitution. This field describes
argument binding. A definition can still require token replay.
A successful function substitution shares its `entity_id` with the
nested `template.function` event. The nested event records whether the
specialization was declared or cached and how each argument was bound.
`can_substitute` marks nested operations
tentative. Follow `previous` from a publication to the staged definition.
An unsuccessful constant evaluation may stage a class without publishing
it.

`rule` gives a clause label. `tentative` includes nested operations in a
trial. A substitution failure can explain an unsatisfied constraint
even when the program compiles. A captured `reason` carries a diagnostic
code, location and message. An interrupted event has no final decision.
The trace records the operations the implementation performed. It omits
unevaluated alternatives and further entries after `limits.trace_events`
is reached. Check `truncated` before drawing conclusions from an absence.

## Budgets

The request transport accepts up to 8 MiB. Replay accepts a saved result up to 16 MiB plus the CLI newline. The limits below apply to one job.

| Key | Default | Range |
|---|---:|---:|
| `vm_steps` | 1,000,000 | 1–100,000,000 |
| `vm_memory` | 64 MiB | 1 byte–256 MiB |
| `vm_depth` | 512 | 1–1,024 |
| `output_bytes` | 1 MiB | 0–4 MiB combined stdout and stderr |
| `result_bytes` | 16 MiB | 1 KiB–16 MiB encoded JSON |
| `trace_events` | 1,000 | 0–10,000 |

The event limit applies independently to each requested log. Trace overflow preserves the guest result and marks the trace truncated. An oversized result is replaced by a small `E.result.limit` envelope. These limits do not bound total compiler memory, serialization work or wall time. Use external isolation for untrusted input.

## C ABI 1.0

See [cfcpp.h](../src/engine/cfcpp.h) and the [C11 consumer](../tests/wire.c). Link the archive with a C++ linker.

```sh
cc -std=c11 -Isrc -pthread -c tests/wire.c -o build/client.o
c++ build/client.o build/lib/libcfcpp.a -pthread -o build/client
build/client <examples/requests/range-23.json
```

`cf_abi_version()` packs the major in the upper 16 bits and minor in the lower 16. Use `cf_engine_create(NULL, 0, &engine)` or pass the empty JSON object. The configuration limit is 4,096 bytes. Both create and submit need a writable output handle, cleared on failure.

`cf_submit` borrows a non-null byte buffer until the synchronous call returns. There is one in-flight request per engine and no thread affinity across calls. A second thread may use `cf_cancel` until submission finishes. Cancellation is cooperative and may arrive after the last poll. Wait for calls to finish before releasing the engine.

`cf_result_bytes(result, &size)` borrows immutable bytes until `cf_result_release`. Copy exactly that length. There is no required terminator. A null result gives null and size zero. A null size pointer gives null. Results can outlive the engine. Release each owned handle once via its matching library function. Both release functions accept null.

| Status | Meaning |
|---|---|
| `CF_OK` | Success. A submitted result carries its own job status. |
| `CF_INVALID_ARGUMENT` | Invalid pointer or configuration |
| `CF_BUSY` | A submission is already active |
| `CF_IDLE` | No active job to cancel |
| `CF_OUT_OF_MEMORY` | Allocation failed |
| `CF_INTERNAL_ERROR` | Unexpected exception at the C boundary |

`make protocol` checks CLI, ordinary checked execution, replay and the C client, including cross-thread cancellation. It also checks the schemas when Python's `jsonschema` package is available.

`make provider-parity` runs the same projects through C++ disk and memory providers, JSON, C and replay. It compares values, streams, VM steps, diagnostics and lifetime logs. Cases include standard library imports and partitions, the change in fold constraint ordering, erroneous reads, and a union inspection that succeeds at runtime but is rejected in constant evaluation.
