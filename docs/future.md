# Experimental dialect `future`

Use `-std=future` to select the experimental dialect. The current baseline is the [C++26 working draft N5050](https://timsong-cpp.github.io/cppwp/n5050/). It inherits the current compiler's scope of support and limitations for C++26. The proposal registry is currently empty, so selecting this mode does not automatically enable any proposals. The default language mode remains C++23.

```sh
cfcpp --list-proposals --pretty
cfcpp -std=future --target=vm example.cpp -o example.cfvm
cfcpp-vm example.cfvm
cfcpp-check --matrix -std=future example.cpp
```

## Selection and Identification

* Once proposals are available, specify `--proposal=PnnnnRn` more than once to select explicit WG21 paper revisions. Proposal selection is independent of option order. The last `-std=` option selects the language mode. The CLI accepts lowercase IDs and deduplicates them. A proposal in a standard mode, an unknown revision, or an empty name produces `E.driver.proposal`.
* `__cplusplus` remains the baseline `202603L`. `__CFCPP_FUTURE__` is predefined only in experimental mode. Each enabled proposal has its own `__CFCPP_PROPOSAL_PnnnnRn__`. Defining macros yourself does not change the parser's feature switches.
* The JSON description of `--list-proposals` is available in the manuscript. The `--format=full` for the frontend tree, CFIR, and dependency scans, as well as the `proposals` in compatibility reports, analysis results, and VM results, list the actually enabled numbers. P1689 output retains its original format.
* `cfcpp-check --matrix` compares the three standard modes by default. Adding `-std=future` adds a fourth row to test the experimental configuration independently. In experimental mode, `--headers` checks the baseline header inventory.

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

The IR reader validates the baseline, proposal list, and their normative order, requiring that any explicitly specified dialect matches the input. Merging CFIRs demands identical configurations, prohibiting the mixing of empty lists for `future` and `c++26`. This check is not performed when native object files are passed to the system linker, so build systems should include the dialect, baseline, and list in their cache keys.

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
