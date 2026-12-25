# Experimental dialect `future`

Use `-std=future` to select the experimental dialect. The current baseline is the [C++26 working draft N5050](https://timsong-cpp.github.io/cppwp/n5050/). It inherits the current compiler's scope of support and limitations for C++26. All proposal revisions are off by default. The default language mode remains C++23.

```sh
cfcpp --list-proposals --pretty
cfcpp -std=future --target=vm example.cpp -o example.cfvm
cfcpp-vm example.cfvm
cfcpp-check --matrix -std=future example.cpp
```

## Selection and Identification

* Specify `--proposal=PnnnnRn` more than once to select explicit WG21 paper revisions. Proposal selection is independent of option order. The last `-std=` option selects the language mode. The CLI accepts lowercase IDs and deduplicates them. A proposal in a standard mode, an unknown revision, or an empty name produces `E.driver.proposal`.
* `__cplusplus` remains the baseline `202603L`. `__CFCPP_FUTURE__` is predefined only in experimental mode. Each enabled proposal has its own `__CFCPP_PROPOSAL_PnnnnRn__`. The preprocessor rejects attempts to define or undefine either kind of profile macro.
* `--list-proposals` reports the registered revisions, summaries, dependencies and conflicts. The frontend tree, CFIR, full dependency scans, compatibility reports and VM results identify the effective configuration. P1689 output retains its original format.
* `cfcpp-check --matrix` compares the three standard modes by default. Adding `-std=future` adds a fourth row to test the experimental configuration independently. In experimental mode, `--headers` checks the baseline header inventory.

## Integer width literals

Include `<cstdint>` and use `std::literals::integer_literals` for
`i8`, `i16`, `i32`, `i64` and their unsigned counterparts.
The following example compiles in any of the three profiles.

```cpp
#include <cstdint>
using namespace std::literals::integer_literals;
static_assert(255u8 == 255);
int main() { return 42i16; }
```

```sh
cfcpp -std=future --proposal=P1280R2 --run --json width.cpp
```

| Revision | Declaration | Signed result for `i16` | Feature macro |
|---|---|---|---|
| [P1280R0](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2018/p1280r0.html) | `constexpr` | `int16_t` | `201810L` |
| [P1280R1](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2019/p1280r1.html) | `constexpr` | `int_least16_t` | `201810L` |
| [P1280R2](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2019/p1280r2.html) | `consteval` | `int_least16_t` | `201906L` |

The papers leave the value of `__cpp_lib_integer_literals` open.
cfcpp uses the month on each cover in `<version>` and `<cstdint>`.
Exact and least-width typedefs can denote the same target type. To
distinguish R2 from R1, try an explicit call of `operator"" i16` with a
non-constant argument. Literal syntax checks the positive magnitude
against the result type's maximum, including in unevaluated operands.
The unary minus in `-128i8` applies after the literal is formed.

The [registry](../src/base/future.cpp) resolves transitive dependencies
before publishing a sorted profile. A missing dependency, a cycle, a
conflict in either direction or competing revisions of one paper reject
the whole addition. Today's entries are independent revisions of a
single paper. [Embedding tests](../tests/embedding.cpp) also exercise
dependency graphs with synthetic entries.

## Historical race wording

[CWG 1953](https://cplusplus.github.io/CWG/issues/1953.html) changed the
conflict test for overlapping object lifetimes. The [VM checker](ANALYSIS-VM.md#thread-schedules)
uses the correction by default. Use `--defect-policy=as-written` to
compare that specific test with the selected draft. This option does
not restore every rule in the draft. The profile continues to list
the incomplete historical coverage in `unresolved`.

| Edition | Default conflict rule | As written |
|---|---|---|
| C++20 | CWG1953-20241108 | [N4861](https://timsong-cpp.github.io/cppwp/n4861/intro.races#2) |
| C++23 | CWG1953-20241108 | [N4950](https://timsong-cpp.github.io/cppwp/n4950/intro.races#2) |
| C++26 and future | [N5050](https://timsong-cpp.github.io/cppwp/n5050/intro.races#2) | N5050 |

The [example](../examples/lifetime-race.cpp) deliberately races two
placement constructions without initializing the scalar member. Run it
only in the checked VM. Inspect `analysis.conflict_rule`,
`analysis.lifetime_conflicts` and `analysis.witnessed_violations`.

~~~sh
for policy in implementation as-written
do
  python3 scripts/request.py --stdlib --std c++23 --defect-policy "$policy" \
    --thread-schedules --quantum 4096 --explore 2 examples/lifetime-race.cpp |
    build/bin/cfcpp --request >"build/$policy.json"
done
~~~

The default checker finds a conflict in each order. The earlier rule
checks ordinary modifications and reads. These two operations change
only lifetimes, so the earlier test finds no conflict on either path.
Separate validity checks, such as access after destruction, still run.

## Dated issue resolutions

The `future` profile accepts a separate, date-pinned selection for
[CWG 3189](https://cplusplus.github.io/CWG/issues/3189.html).
This experiment implements the May 19, 2026 proposed deletion test
for defaulted destructors of union-like classes. It leaves the
[N5050 rule](https://timsong-cpp.github.io/cppwp/n5050/class.dtor#7)
in place in ordinary C++26 and in a plain `future` profile.

```sh
build/bin/cfcpp-check --matrix -std=future --resolution=CWG3189-20260519 examples/union-destructor.cpp
python3 scripts/request.py --std future --resolution CWG3189-20260519 examples/union-destructor.cpp |
  build/bin/cfcpp --request
```

The [example](../examples/union-destructor.cpp) contains two unions
whose variants are scalars. One has a default member initializer and
the other has only a converting constructor. N5050 deletes the implicit
destructors. With the issue enabled the program returns 42. A variant
of class type needs additional checks when it has a default member
initializer or the containing class has a user-provided constructor.
The tests include arrays and variants declared by anonymous unions.

Use `--list-proposals` to inspect available resolutions and their scope.
The driver accepts repeated and lowercase options. The resolved list
is sorted and unique, separately from the selected papers. The profile
defines `__CFCPP_RESOLUTION_CWG3189_20260519__`. Unknown dates,
selection outside `future` and requests combining a selection with
`defect_policy: as-written` fail. A single selection does not recover
every historical interpretation of a draft.

## Replay and Linking

The following fields in CFIR collectively identify the current experimental configuration and remain stored within `module` when generating the VM image.

```json
{
  "standard": "future",
  "base_standard": "c++26",
  "base_draft": "n5050",
  "proposals": []
}
```

A nonempty resolution list adds `"resolutions": ["CWG3189-20260519"]`.
A missing list preserves the original experimental profile. CFIR and
module images must agree on the resolution set. The IR reader validates
the baseline, proposal list, and their normative order, requiring that any explicitly specified dialect matches the input. Merging CFIRs demands identical configurations, prohibiting the mixing of empty lists for `future` and `c++26`. This check is not performed when native object files are passed to the system linker, so build systems should include the dialect, baseline, proposal list and dated resolutions in their cache keys.

## Verify the new proposal

1. Register the specific implemented paper numbers and titles in `src/base/future.cpp`. Semantic branches invoke `Dialect::enabled`, and library headers are controlled by the corresponding experimental macros. The registration itself does not alter semantics.
2. Add regression tests in `tests/future.py` for enabled, disabled, error revision, cross-tool round-trip, and standard mode isolation. Provide separate cases and rationale for experimental behavior.
3. Run `make future` and `make test TEST_FLAGS=--strict`. The former replays the C++26 baseline test cases with an empty proposal set, producing independent results in `build/future.json` and `build/future.xml`. It is not counted toward the coverage of the three standard modes. Passing the baseline tests does not prove full conformance to the entire draft.

## Comparing specialization decisions

A source can be accepted in every edition while selecting different
definitions. Trace the [example](../examples/specializations.cpp) in all
four profiles or save one replayable check.

~~~sh
build/bin/cfcpp-check --target=vm --matrix --trace-specializations -std=future --pretty examples/specializations.cpp
python3 scripts/request.py --check --std future --trace-specializations examples/specializations.cpp |
  build/bin/cfcpp --request >build/selection.json
build/bin/cfcpp --replay build/selection.json
~~~

The example has three decisions. Substitution of `void&` fails in the
partial specialization of `Check<void>`, so it uses the primary. For
`Check<int>` the same candidate wins. The constrained variable
specialization for `pick<int *>` fails its size check. Running the example
returns 42. A discarded substitution failure appears only in the trace.

The matrix gives each source and mode its own `specializations` log,
including rejected rows. Compare the instance, source locations and
outcomes within each profile. Event numbers are local to one log.
For the four-profile test in [future.py](../tests/future.py), C++20
chooses a partial specialization. A conditional declaration supplies
an explicit specialization from C++23 onward. This exercises comparison
without assigning an experimental paper number to a preprocessor test.

The request builder accepts repeated `--proposal=PnnnnRn` arguments.
The CLI and job adapter validate them against the same registry.
A formatted ID alone grants no support. Use one request per profile and
retain the resolved manifest with each result. Replay checks the saved
configuration exactly. To compare another revision, submit a new request.
