# CFIR translation validation

[`cfcpp-verify`](../scripts/verify.py) asks whether a candidate function
preserves each defined execution of its input. It runs
[`cfcpp-opt`](../src/ir/opt.cpp) as a separate process to validate both
modules and normalize them at `-O0`. By default the candidate is the
actual `-O2` output. Pass `-O1` to exercise a different level or
`--against file.cfir` to compare a separately generated transformation.
The checker reports JSON on standard output.

~~~sh
make -j2
build/bin/cfcpp-fe --target=x86_64-linux -std=c++26 \
    tests/verification/scalars.cpp > build/before.cfir
build/bin/cfcpp-opt -O2 build/before.cfir > build/after.cfir
build/bin/cfcpp-verify build/before.cfir --against build/after.cfir \
    --function guarded_division --emit build/obligations > build/proof.json
~~~

`--function` selects an exact CFIR symbol and can be repeated. The default
selection includes every function. Selected functions can call other
functions from their own module. The result covers only the selected
entry points. A source path of `-` reads from standard input. The tool
checks the target, dialect, globals, function interfaces and linkage
before comparing any code.

Python 3.11 or newer suffices to export the formulas with
`--emit-only --emit DIR`. Solving requires the Z3 shared library
(`libz3-4` on Debian). No Python solver bindings are needed. The default
solver timeout is 5,000 milliseconds per query. Override it with
`--timeout N`. Each query starts in a fresh solver context.

## Relation

For a particular input tuple `a`, a function has one of three outcomes.
It returns a value (or void), traps explicitly, or encounters an undefined
operation. Let `D(f,a)` mean the first two outcomes. The check searches
for a witness to

~~~text
D(source,a) and
    (not D(target,a) or
     trap(source,a) != trap(target,a) or
     (returns(source,a) and value(source,a) != value(target,a)))
~~~

The last term is omitted for void results. Each function has two
independent quantifier-free bit-vector queries.

* The domain query asks whether any source input is defined.
* The violation query asks whether a common argument tuple witnesses a
  violation. A target can define more inputs. For example, folding
  unsigned `x / x` to `1` preserves the defined domain. Introducing
  that division as a replacement for a literal `1` fails for zero.

Counting bits of a complemented operand uses one minus each original
bit as an integer summand. An additional query checks every such
replacement against extraction from the actual complemented word. It
searches for any unequal pair without assuming a defined source path.
An inconclusive lemma prevents a successful proof.

| Status | Interpretation |
| --- | --- |
| `PROVED` | The domain is satisfiable, all encoding lemmas hold and the violation is unsatisfiable. |
| `COUNTEREXAMPLE` | A concrete argument list witnesses a difference. Both outcomes are recorded. |
| `VACUOUS` | No source input is defined. |
| `UNKNOWN` | The solver did not decide a query within its limits. |
| `UNSUPPORTED` | The function lies outside the model. |
| `EMITTED` | The formulas have been exported without solving. |

Exit status 0 requires all selected functions to be proved, or all to be
exported in export-only mode. Exit status 1 indicates a counterexample
or an incomplete check. Invalid inputs and tool errors give status 2.

## Integer model

The model identifier is `cfcpp.integer/1`. It describes native CFIR.
The checked VM has additional observable diagnostics and uses a separate
optimization policy.

* Arguments are arbitrary bit vectors of the declared widths. A boolean
  occupies a byte and admits zero and one. Integer conversions truncate,
  sign extend or zero extend according to the source type and destination
  width. Conversion to bool tests the entire operand for zero.
* Ordinary addition, subtraction, negation and multiplication wrap at
  the result width. This includes signed machine operations. The model
  starts after C++ type checking and promotions. A signed C++ overflow
  can already be undefined at the language level.
* Division by zero, signed minimum divided by minus one (including
  remainder), out-of-range shift counts, invalid boolean bit casts and
  reads of unwritten slots end the defined path. Signed division truncates
  toward zero. Signed right shifts propagate the sign.
* Equality, ordered comparisons, bitwise operations and bit counts use
  the operand width. Both leading and trailing zero counts of zero give
  the width.
* The checker traverses reachable instructions in topological order.
  Branches add path guards. At a join, a store changes memory only under
  its guard. A stack slot has a written predicate and a single access
  type spanning the entire allocation. An address is an opaque local
  identity. The model permits storing and selecting such identities
  inside the frame. No address can be observed numerically or escape.
* Direct calls use bodies in a closed module. Each has private storage.
  A callee's result and trap predicates affect only paths reaching the
  call. Resource exhaustion and interposition by other modules are
  outside the relation.

The checker declines reachable cycles, recursive or unresolved calls,
replaceable callees, variadic functions, floating-point arithmetic,
addresses crossing a function boundary, partial and mixed-type stack
accesses, globals accessed by code, volatile operations and atomics.
It limits call depth to 64 and expanded instructions and possible stack
accesses to 100,000 per comparison. It does not model machine-code
generation, ABI interoperability, C++ object lifetimes or concurrency.
The CFIR parser, model translation, solver and their execution environment
are part of the trusted base. A successful result applies to this
function pair under these assumptions.

## Optimizer rules

At `-O2` the [integer simplifier](../src/ir/opt.cpp) folds identities,
absorbing constants, self comparisons and inverse operations. It
eliminates integer round trips through a type at least as wide as the
original. A conversion through bool or a narrower type can discard bits
and remains in the code.

Multiplication by a power of two can use a left shift. Unsigned division
and remainder by the same constant can use a logical right shift and a
low-bit mask. A [shared literal](../tests/conformance/cases/language/integer-reduce-mix.cpp)
keeps its original value for other uses.
[Signed division](../tests/conformance/cases/language/integer-reduce-signed.cpp)
rounds toward zero, so shifting a negative dividend could change the
quotient.

The [IR tests](../tests/run.py) check that a discarded arithmetic result
still leaves calls and volatile accesses observable. The VM preserves
the original checked operations, including a division whose result is
multiplied by zero.

## Reproduction and tests

A `cfcpp.refinement/1` report records the normalized source and target
digests, encoder and optimizer digests, solver version and per-function
operation counts. The files in `--emit DIR` are named by SHA-256.

| Field | File | Expected answer for a proof |
| --- | --- | --- |
| `source_sha256`, `target_sha256` | `<digest>.cfir` | Both pass `cfcpp-opt --verify`. |
| `domain_sha256` | `<digest>.smt2` | `sat` |
| `violation_sha256` | `<digest>.smt2` | `unsat` |
| `lemmas_sha256`, when present | `<digest>.smt2` | `unsat` |

Each SMT-LIB file is self-contained and uses `QF_BV`. Pass the file
directly to a compatible solver for independent replay. To reproduce a
counterexample, use `cfcpp-vm --json --entry=NAME --arg=N ... FILE` on
both CFIR files with the reported arguments in order. Encode an unsigned
argument above the signed 64-bit maximum by subtracting 2 to the power
64. Interpret an unsigned 64-bit result modulo the same power.

~~~sh
make verify-ir
make verify-ir VERIFY_FLAGS='--target aarch64-windows --year 26'
~~~

The [suite](../tests/verification/run.py) writes
`build/verification.json` and `build/obligations/`. It checks the
digests of the exported files, verifies each expected status and
replays both sides of every counterexample with `cfcpp-vm`. The
[relations](../tests/verification/cases.py) give each case a stable
identifier, source, candidate and expected outcome. They include
identity laws, width conversions, division, shift and remainder guards,
branch merges, indirect local stores, inserted and removed traps, and
deliberately invalid transformations. The suite also validates real
optimizer output at both levels. It compiles the
[same C++ input](../tests/verification/scalars.cpp) for each of the
three editions and six native targets. The suite uses a 20-second
limit per solver query. The regular regression target exercises
solver-independent export.

## Checked storage model

### Symbolic checks

The interpreter and [the predicates](../tests/verification/byte_laws.cpp)
include the same [mask operations](../src/ir/byte_state.hpp). A live byte
has a known mask `k` and an indeterminate mask `i`. They are disjoint,
and all remaining bits are erroneous. The predicate inputs use
`k & ~i` for the known mask. Every disjoint pair is its own preimage,
so this construction reaches every valid pair. The same argument holds
for reducing a bit index to its low three bits and for mapping a byte
to the three live categories.

`make verify-ir` checks eleven predicates for each draft and native
target at `-O0` and `-O2`. The reference returns true for every input.
The candidate must therefore be defined and true on that entire domain.

| Predicates | Property |
| --- | --- |
| `deposit`, `update` | An arbitrary bit takes its data and category from the selected input. |
| `disjoint` | A valid pair of masks remains disjoint after every write. |
| `compression`, `recover` | A single tag suffices exactly for uniform bytes and reconstructs both masks. |
| `observe`, `merge` | Reading a mask agrees with a scan of all eight positions, and two observations combine as a union. |
| `read_after_write`, `neighbors` | Reading back a nonempty selection gives the stored category. Disjoint observations are unchanged. |
| `last_write`, `commute` | A later write supersedes an earlier one on the same selection. Disjoint writes commute. |

The initial masks are disjoint, so the preservation check supplies the
inductive step for repeated updates. Four incorrect predicates exercise
counterexample generation and VM replay. The proof covers the compiled
CFIR of the scalar helpers under the integer model. It assumes the
frontend lowering, solver and encoder are correct. Sparse map management,
pointer access, and lifetime checks are outside the symbolic model.

### Execution checks

The [storage checks](../tests/verification/storage.py) compare
[`cfcpp-vm --batch`](vm.md#batch-execution) with a finite reference
model for C++26. Each byte is an eight-character string, low bit first.
The input alphabet `0EI1` encodes a known zero, an erroneous bit, an
indeterminate bit and a known one. Each raw VM argument indexes that
alphabet. The generated CFIR obtains the two unknown states from
automatic storage with and without `[[indeterminate]]`.

A field observation first selects a contiguous substring. Any `I` in
the substring requires an undefined-behavior diagnostic. Otherwise
any `E` requires an erroneous-behavior diagnostic. A fully known
substring gives an unsigned integer. The suite checks the source
location as well as the category, so an early failure during an
allowed transfer fails the comparison.

| Rule | Operation before observation |
| --- | --- |
| `field` | Read the field directly |
| `copy` | Copy the representation over a partially initialized byte, then transfer the field through a scalar |
| `scalar` | Transfer the whole value through a scalar, then select the field |
| `assign` | Assign the field to the reflected position in a known byte and read the whole byte |
| `overwrite` | Write a known value to the field and read the whole byte |

A scalar transfer gives all transferred bits the scalar's category.
A representation copy preserves each bit. An independent count checks
the outcomes for each width and position. If a rule depends on `n`
bits, any states outside them are unrestricted. With one known choice
per bit, exactly `3^(8-n)` maps give a fully known result and
`2^n * 3^(8-n)` maps exclude indeterminate bits.

~~~sh
make verify-storage STORAGE_FLAGS='--mode sample'
make verify-storage
make verify-storage STORAGE_FLAGS='--mode values'
~~~

| Mode | Input bytes per rule and field | Observations for all 36 fields |
| --- | ---: | ---: |
| `sample` | 10 | 1,800 |
| `maps` (default) | 6,561 initialization maps and 255 additional fully known bytes | 1,226,880 |
| `values` | All 65,536 combinations of the four symbols | 11,796,480 |

The report in `build/storage.json` uses `cfcpp.storage/1` and records
per-field outcomes and SHA-256 digests. Each module is retained in
`build/storage/<digest>.cfir`. On a mismatch the suite writes the
offending request to `build/storage/<digest>.jsonl` for replay.

~~~sh
cfcpp-vm --batch -O2 build/storage/$digest.cfir < build/storage/$digest.jsonl
~~~

These checks cover the indicated finite state space and instruction
sequences. The model assumes live storage and single-threaded
execution. It does not establish refinement for arbitrary memory
operations, object lifetimes or the C++ frontend.
