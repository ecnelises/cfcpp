# C++ standards review

The [current audit](audit.md) describes the requirement matrix,
multi-compiler comparisons, source coverage and self-hosting checks.
The historical Apple Silicon VM run covers the compiler and library changes
in `8d13da2f`, including the [second builtin migration](builtins.md#type-transformations-and-classification).
The build preceded the commit and carries the revision stamp `c3a3b072`.
The inventory matched the frozen compiler, headers, cases and runtime
models by digest. The subsequent trace and namespace lookup changes had
separate checks below. See the [roadmap](ROADMAP.md) for next steps
and the [implementation guide](status.md) for feature limits.

## Windows x64 handoff

Windows tables use the current `x86_64-windows-gnu` label for the original
GNU ABI. Earlier reports stored the shorter name `x86_64-windows`.
See the [target migration notes](windows.md#windows-on-x64).

An MSVC Release build of `6139fbd2` on x64 Windows passed all 52,006 VM
observations from 11,817 sources. C++20 accounted for 14,457, C++23 for
16,756 and C++26 for 20,793. Both `-O0` and `-O2` ran for executable
cases. The total includes 2,920 VM-specific checks for undefined,
erroneous and implementation-policy behavior. These cases do not enter
the native or reference runs.

The module, ODR, constraint and template parameter check at `5e5ce364`
passed 2,388 observations on each of the VM and two Windows targets
from 622 sources. The native profiles each executed 1,702 programs.
The other 686 observations per target checked translation. Independent
compilation also exercised four declaration-only module interfaces
after removing their sources, using the provider object and semantic
image with both optimization levels in all three editions.

Focused suites overlap the full matrix. Counts describe observed
configurations and do not measure the fraction of a standard implemented.

## Deciding when to claim support

Review each edition separately. A claim about one Windows target can
name the compiler revision, target library, SDK, tested configurations
and known restrictions. A claim of full conformance needs a wider audit.
For each applicable language and library requirement, identify the
normative wording, account for the published text and defect reports,
document implementation choices, and resolve known counterexamples.
Record unreviewed areas even if nearby examples pass. A C++26 result
against N5050 remains specific to that draft.

The [review list](../tests/conformance/requirements.toml) for the
inventory snapshot at `1b6ea30b` had 1,315 entries, 140 implemented and
1,175 partial. This is a selected subset. The totals apply edition
overrides and count a shared requirement once in each applicable edition.

| Edition | Applicable test files | Labels cited / indexed | Reviewed as implemented | Reviewed as partial |
| --- | ---: | ---: | ---: | ---: |
| C++20 | 18,475 | 1,574 / 2,464 | 92 | 1,025 |
| C++23 | 19,767 | 1,798 / 3,003 | 123 | 1,065 |
| C++26 | 22,419 | 2,156 / 3,460 | 137 | 1,175 |

There are 22,526 distinct files. A clause label can cover many rules,
including rules about diagnostics, complexity and behavior on failure.
Neither a cited label nor a successful include establishes those rules.
To assess a release candidate, freeze its sources, compiler, headers,
runtime and cases together. Run the full VM and target matrices, check
independent module consumers, repeat the bootstrap and exercise external
projects. Investigate reference differences with reduced examples.
Keep missing capabilities, unexecuted programs and environment errors
visible in the report.

### Windows x64 follow-up after the inventory snapshot

The partition using-declaration checks at `86a32f7f` add 41 cases.
The VM, Windows GNU and Windows MSVC targets each passed 228 observations.
The 35 positive cases also ran separately after removal of provider
sources and intermediate images, with 210 passes per target. MSVC as a
reference passed 111 of 123 checks. It accepted four negative cases in
each edition involving module-linkage entities in an exported
using-declaration. See [module.interface](https://eel.is/c++draft/module.interface).

The 73 template ordering and deduction cases at `bf973d10` passed 405
observations on each target. The MSVC reference passed 216 of 219.
It rejected [an explicitly supplied alias template](../tests/conformance/cases/templates/order-bound-pack-alias.cpp)
in all three modes. These targeted results overlap larger runs. They do
not update the snapshot totals or establish conformance for an edition.

## Default arguments and calls through class objects on Windows

These development runs use C++20, C++23 and C++26 on Windows x64.
The first three result columns include related regressions. The last
column compares only the new files with cl, once per applicable edition.
The selections overlap and use successive compiler builds.

| Change | Files | VM | Windows GNU | Windows MSVC | New files | cl agreed |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Local declarations in semantic modules (`44a6f651`) | 44 | 249/249 | 249/249 | 249/249 | 11 | 30/33 |
| Character literal types (`bea03356`) | 74 | 409/409 | 409/409 | 409/409 | 7 | 15/21 |
| Qualified declarators (`6d2e29bc`) | 13 | 57/57 | 57/57 | 57/57 | 13 | 39/39 |
| Class hiding and access (`1c087efe`) | 789 | 4,345/4,345 | 4,345/4,345 | 4,345/4,345 | 9 | 27/27 |
| Prefix iterator operations (`d2fec03f`) | 50 | 276/276 | 276/276 | 276/276 | 5 | 15/15 |
| Qualified enumerators (`9c67a811`) | 15 | 65/65 | 65/65 | 65/65 | 15 | 32/42 |
| Surrogate calls (`2c3170e9`) | 154 | 757/757 | 757/757 | 757/757 | 35 | 98/104 |
| Unused default arguments (`4ebfe734`) | 16 | 72/72 | 72/72 | 72/72 | 16 | 45/48 |
| Braced arguments in templates (`f5ff1a55`) | 7 | 36/36 | 36/36 | 36/36 | 7 | 21/21 |

A single driver built from `4ebfe734` passed all 507 observations per
target on the 111 new files through that revision. An overlapping run
of 800 files passed 3,862/3,862 per target. The 111 files gave 329
reference observations with cl, including 301 agreements, 25 different
outcomes and three compiler errors. The seven later files were run
separately. A wider check of 130 files at `f5ff1a55` passed 714/714
per target. Each run counts a diagnostic once per applicable edition
and target. Runtime checks use both `-O0` and `-O2`.

The Release executable at `619c6a26` repeated all 118 new files in
one run. VM, Windows GNU and Windows MSVC each passed 543/543. The
SHA-256 of this driver was
`eeddb81d37eca503bd41446f2ac5b11ede4248ac123a0f14b376d2d951dad889`.
All 1,629 observations passed without skips. This selection overlaps
the rows above and excludes the rest of the conformance inventory.

The module runs also built independent importers after removing the
provider sources. On each Windows ABI six local-declaration programs
passed 36/36 executions and four character-literal programs passed
24/24. Five more programs with braced arguments passed 30/30 on each
ABI. Each used a semantic interface and separate objects. See the
[linker diagnostics](windows.md#windows-validation-snapshots).

The cl results include three C2015 errors for a
[UTF-8 numeric escape](../tests/conformance/cases/modules/units/semantic_character_types.cppm).
cl accepted the [private destructor](../tests/conformance/cases/diagnostics/dependent-block-lifetime.cpp)
and [character null pointer](../tests/conformance/cases/diagnostics/character-null-dependent.cpp)
examples. It also accepted a
[deleted converting constructor](../tests/conformance/cases/diagnostics/argument-demand-deleted.cpp)
in an unused default argument. The enum differences cover foreign
and scoped enumerators and arithmetic on distinct enum types in C++26.
For object calls, cl accepted an ambiguous base conversion and rejected the
[ref-qualified pair](../tests/conformance/cases/language/surrogate-call-ref-qualifier.cpp).
These counts report agreement with test expectations. Reference
compilers can disagree with each other.

## Independent Windows module consumers

At `73d36791`, 38 partition cases passed 198/198 observations on each
of the VM, Windows GNU and Windows MSVC targets. A separate test built
26 of those programs one translation unit at a time. The client had
only the final semantic image. It linked against previously produced
CFIR or COFF files from the providers. Each target passed 156/156
runs across the three editions at `-O0` and `-O2`. The GNU links issued
LNK4210 for the custom startup path. All 307 module tests also passed.

The cl reference runs used different inputs from each other. For the
19 default-argument cases at `3b4c363a`, cl matched 51/57, accepted a
duplicate definition three times and exited with 0xC0000005 three times
on the member case. For the 19 semantic partition cases at `73d36791`,
cl matched 48/57. It accepted duplicate method and object definitions
in each edition and exited with 0xC0000005 on
[the member case](../tests/conformance/cases/modules/semantic-part-member.cpp)
in all three modes. The crashes give no reference verdict.

The cfcpp checks include existing regression cases in addition to the
new examples. Each cfcpp column counts runs at both optimization levels
and one diagnostic check per applicable edition. The cl comparisons
cover the new files once per edition with the corresponding MSVC mode.

| Change | Files | VM | Windows GNU | Windows MSVC | New files | cl matches |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Variable template-ids (`0fc8b02e`) | 66 | 347/347 | 347/347 | 347/347 | 8 | 24/24 |
| Functional conversions (`dab7153d`) | 55 | 321/321 | 321/321 | 321/321 | 6 | 18/18 |

For an additional check, the driver compiled the provider to an AMD64
object and a semantic interface. Each unit had declarations and no token
stream. The check removed the interface source before compiling the
importer, linked the separate objects and checked for exit code 42.
Five [variable template](modules.md#variable-template-applications)
programs passed 30/30 checks on each Windows ABI. Three programs with
[functional conversions](../tests/conformance/cases/modules/semantic-construct-args.cpp)
passed 18/18 on each. These runs overlap the examples above.

The negative checks include a deleted constructor, a missing referent,
an excess scalar argument and a narrowing conversion. The module suite
also checks that the narrowing diagnostic refers to the use of the
function parameter in the provider.

## Class template lookup and dependent declarations on Windows

These overlapping checks use successive frontend builds. Each cfcpp
column counts the applicable edition, target and optimization settings.
Execution cases ran at both `-O0` and `-O2`. Diagnostic cases ran once
per applicable edition. The cl comparisons used one setting per edition.

| Change | Files | VM | Windows GNU | Windows MSVC | cl matches |
| --- | ---: | ---: | ---: | ---: | ---: |
| Calls in class templates (`1e878297`) | 173 | 789/789 | 789/789 | 789/789 | 456/519 |
| Bound template names (`e7f49a7b`) | 46 | 250/250 | 250/250 | 250/250 | 69/75 |
| Dependent qualifiers (`8f264bb1`) | 108 | 380/380 | 380/380 | 380/380 | 102/125 |
| Alignment and local lookup (`65d20b1d`) | 144 | 561/561 | 561/561 | 561/561 | 93/99 |

The first reference group accepted 21 negative cases in three modes.
The second accepted two access violations in each mode. The third
includes 11 differences involving reflection, nine involving pack
indexing and three involving class members. The last row compares
only the 33 new files with cl. The six differences involve a weaker
alignment and a pack expansion. Reference results measure agreement
with the individual test expectations.

The [pack indexing test](../tests/conformance/cases/templates/pack-index-qualified.cpp)
previously relied on implicit type interpretation in block declarations.
It now uses an alias for the indexed type and explicit `typename` for
the other dependent qualified names. The same values, static assertions
and runtime result are checked. Separate negative inputs retain the
block declarations without `typename` to check the diagnostics
under the [draft type-only context rules](https://timsong-cpp.github.io/cppwp/n5050/temp.res.general).
The pack and splice forms apply only to the C++26 draft.

A broader C++26 VM run through `ce890c73` passed 15,863 observations
across 5,209 language, 5,176 diagnostic, 4,022 template and 1,456 module
files. It executed 10,443 programs at `-O2`, checked 5,243 rejections,
evaluated 166 constant-expression cases and accepted 11 additional
translations. The eight failures in the preceding run, including six
standard module inputs, a local template parameter and the pack
indexing declaration, passed in the new run.

## Definition-time lookup and specialization on Windows

Each row comes from a separate group of files. The cfcpp column gives
the count **per target**, identical for the VM, Windows GNU and Windows
MSVC. Execution tests used `-O0` and `-O2`. Diagnostics ran once per
applicable edition. The cl reference ran once per applicable edition.
The groups overlap and use successive development builds.

| Change | Files | cfcpp passes per target | cl matches |
| --- | ---: | ---: | ---: |
| Qualified friend special members and conversions (`65a226f6`) | 74 | 354/354 | 198/222 |
| Incomplete arguments and evaluation of bodies (`7f984640`) | 40 | 201/201 | 120/120 |
| Conditional class results (`bf4758f5`) | 30 | 168/168 | 90/90 |
| Floating overloads of `std::abs` (`a571988a`) | 30 | 155/155 | 75/85 |
| Leading global qualifier (`ce1b87b6`) | 93 | 477/477 | 276/279 |
| Member variable template patterns (`9ca3ff4b`) | 64 | 330/330 | 186/192 |
| Non-member operators (`2904840f`) | 23 | 120/120 | 63/69 |
| Namespace of a specialization (`2a2e0fec`) | 49 | 255/255 | 141/147 |
| Fixed local arguments (`80f26068`) | 96 | 408/408 | 267/288 |

The floating-point differences are five constant evaluations in each
of the C++23 and latest modes. For qualified friends cl accepted three
negative cases and rejected five positive cases across all three modes.
For member templates it accepted an ambiguity and rejected a
[renamed parameter](../tests/conformance/cases/templates/static-member-pattern-rename.cpp).
Other differences include lookup behind a global qualifier, ambiguous
operators, the scope of a specialization and seven missing diagnostics
for local arguments. A wider VM run on the local changes passed all
5,557 observations on 1,652 files.

## Enclosing classes and qualified template names on Windows

These targeted results include C++20, C++23 and C++26. Execution tests
used both optimization levels and diagnostic tests used one. Each cl
reference is counted once per edition.

| Development changes | Files | VM | Windows GNU | Windows MSVC | cl agreed |
| --- | ---: | ---: | ---: | ---: | ---: |
| [Enclosing classes](status.md#nested-friends-and-qualified-template-names), `020f266c` | 89 | 459/459 | 459/459 | 459/459 | 252/267 |
| Qualified template names, `883ba2d5` | 59 | 327/327 | 327/327 | 327/327 | 150/177 |
| [Dependent type names](status.md#dependent-type-names-and-local-declarations), `16d85736` | 111 | 546/546 | 546/546 | 546/546 | 298/333 |
| Attributed local declarations, `5bcdcbc0` | 38 | 198/198 | 198/198 | 198/198 | 108/114 |

cl accepted five [later sibling](../tests/conformance/cases/diagnostics/enclosing-friend-late-template.cpp)
access cases and nine uses of `template` with
[ordinary members](../tests/conformance/cases/diagnostics/qualified-prefix-ordinary-class.cpp)
in each edition. GCC 14 and Clang 19 rejected these reduced examples
in C++20 mode. Keep the cl differences separate from the cfcpp results.
For the first two rows the tests cover explicit disambiguators.
The rules on omitting a prefix depend on context and edition. Compare
[N4861](https://timsong-cpp.github.io/cppwp/n4861/temp.names) with
[N4950](https://timsong-cpp.github.io/cppwp/n4950/temp.names) and
[N5050](https://timsong-cpp.github.io/cppwp/n5050/temp.names).

The dependent-name row includes twelve [edition differences](../tests/conformance/cases/diagnostics/dependent-prefix-terminal-field.cpp).
For those files cl rejected 22 expected successes and accepted one
expected diagnostic. It also accepted three invalid `sizeof` operands
in each edition, and the [dependent call requirement](../tests/conformance/cases/templates/dependent-prefix-type-ctor.cpp)
selected a different branch in all three. In the last row cl accepted
two template parameter redeclarations in each edition. These counts
compare observations with the individual fixtures. The compiler and
test sources can change between rows.

## Dependent defaults and block declarations on Windows

Each row covers all three editions on Windows x64. Execution cases ran
at `-O0` and `-O2`. Diagnosis cases ran once per edition and target.
The cl column counts separate reference observations.

| Development changes | Files | VM | Windows GNU | Windows MSVC | cl agreed |
| --- | ---: | ---: | ---: | ---: | ---: |
| Grouped declarations, `46a2225d` and `38e71848` | 61 | 345/345 | 345/345 | 345/345 | 183/183 |
| [Default arguments in ordering](status.md#template-bodies-and-deduction), `c4d82827` | 136 | 699/699 | 699/699 | 699/699 | 327/408 |
| [Block lookup](status.md#grouped-declarations-and-block-lookup), `bd93fd7e` | 71 | 297/297 | 297/297 | 297/297 | 171/213 |

The declaration tests use a standard variable template for type identity.
The earlier `__is_same` spelling accounted for 57 cl compilation failures.
Three tests now also check the complete adjusted function type.
In the ordering group cl accepted 54 negative cases, rejected 21 positive
cases and produced six different execution results. In the block group
cl accepted 21 negative cases and rejected 15 positive cases. It diagnosed
six programs at the import or redeclaration before the use under test.
These counts include repeated observations across editions. The
[template head case](../tests/conformance/cases/templates/ordering-default-class-binary.cpp)
is one example of an execution difference. Resolution of defect reports
on template template argument matching can affect these comparisons.

A wider run on the default argument changes passed 10,059 checks on
678 files, 3,353 per target. Separate frozen VM runs passed 93,164/93,164
on 20,196 files at `75c81d9e` and 94,128/94,128 on 20,396 files at
`56b98276`. These inventories overlap. On Debian under WSL, Clang 19
at `7b835087` passed 15/15 CTest entries with module builds enabled.
The separate backend run there had 22 passes and seven skips.

At `75c81d9e` the native runs covered 19,619 files. Windows GNU passed
90,226/90,226. Windows MSVC passed 90,205/90,226 with 21 launch errors
(WinError 225). A later check of ten files including these cases and
other earlier failures passed 49/49 per target on a development driver.
The original errors remain in the frozen results.

A separate cl 19.52.37032 reference run at `0eafef01` covered 19,961
files. Of 53,291 observations, 44,899 matched, 7,520 differed, 177
reported errors and 695 skipped. Of the errors, 144 occurred while
building prerequisite units. The old report used the GNU target label
for the host. Its reference mode, version and predefined macros identify
cl for x64, using C++20, C++23 and latest modes.

## Template ordering and expression lifetimes on Windows

The development builds below used C++20, C++23 and C++26 on Windows x64.
Each execution ran at `-O0` and `-O2`, each diagnostic once per target
and edition. The last column shows independent cl observations at the
reference settings. Rows include older regressions where applicable.

| Change | Files | VM | Windows GNU | Windows MSVC | cl agreed |
| --- | ---: | ---: | ---: | ---: | ---: |
| Template names and partial ordering, `056f616f` | 56 | 297/297 | 297/297 | 297/297 | 162/168 |
| Declaring classes of member pointers, `d1ffa01d` | 65 | 348/348 | 348/348 | 348/348 | 192/195 |
| Hidden friends and namespaces, `6bdfff1c` | 84 | 378/378 | 378/378 | 378/378 | 231/252 |
| Parenthesized aggregate lifetimes, `a9f39e3e` | 42 | 237/237 | 237/237 | 237/237 | 45/126 |
| Conversions to void, `e14c4273` | 33 | 171/171 | 171/171 | 171/171 | 87/99 |

For the first two groups cl accepted three ambiguous variable template
specializations in all three modes. In the friend group cl accepted
five negative programs and rejected two valid programs in each mode.
For the aggregate group, 63 executions gave a different result, 15
invalid declarations compiled and three positive compilations failed.
Even the [original regression](../tests/conformance/cases/initialization/initializer-list-aggregate-lifetime.cpp)
returned 2 with cl. GCC 14 and Clang 19 returned 42 in C++20 mode.
Additional probes differed between GCC and Clang for some array
initializers, omitted members and conditional list expressions.
The void group differs on a return from an integer function, cv-qualified
aliases and destruction of a list following a comma expression.
See [expression lifetimes](status.md#constant-objects-and-reference-lifetimes)
for the implementation choices.

A larger development run for array and member pointer deduction passed
5,379 checks from 359 files. A separate lifetime regression run passed
2,697 checks from 166 files, including earlier reference bindings and
array default initializers. The preceding Windows Release build at
`e9223b88` passed 18/18 CTest entries and a separate run of 286 module
checks. That revision also passed 29 backend checks and 8/8 CTest
entries with GCC 14.2 under WSL, with named module builds disabled.
The long-running standard matrices for that earlier build found two
regressions covered by the friend and aggregate rows above. Counts
from overlapping runs and revisions are separate.

## Reference lifetimes on Windows

These are development builds on the same x64 host. The three cfcpp
columns cover the VM, GNU ABI and Microsoft ABI. Execution uses both
`-O0` and `-O2`. Each diagnostic is counted once per edition and target.
The last three columns describe separate invocations of cl 19.52.37032.

| Scope | Files | VM | Windows GNU | Windows MSVC | cl agreed | cl differed | cl internal errors |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Selected paths and nested aggregates, `68499267` | 85 | 484/484 | 484/484 | 484/484 | 87 | 106 | 60 |
| Constructor reference members, `6340a2a5` | 25 | 102/102 | 102/102 | 102/102 | 27 | 48 | 0 |
| Repeated defaults and reference bounds, `e949bd2b` | 37 | 195/195 | 195/195 | 195/195 | 57 | 45 | 9 |
| Empty bases and reference calls, `e5ca2fa0` | 32 | 156/156 | 156/156 | 156/156 | 72 | 24 | 0 |

The first group includes 34 earlier tests of static and thread-local
bindings. In a serial C++20 retry, all 20 affected sources in that group
reproduced C1001. The nine internal errors for repeated defaults came
from three sources in three modes. In the constructor group, cl accepted
all 16 negative examples in all three modes. Clang 19 rejected the 16
C++20 examples. The [constructor rule](https://eel.is/c++draft/class.base.init)
applies to the initializer actually selected by the constructor.

The wider check with the repeated-default change covered 302 files,
1,553/1,553 observations per target. The installed Microsoft
`<string>` client subsequently exposed a missing distinction between
a zero-sized base and a past-the-end address. The last row exercises
that distinction. Its cl differences were eight accepted negative
examples in each mode. See the
[reference initialization rule](https://timsong-cpp.github.io/cppwp/n4861/dcl.ref)
and [CWG 2823](https://cplusplus.github.io/CWG/issues/2823.html)
on indirection. Some compilers also accept an invalid reference
argument if its value is never read.

## Braced arguments and deduction on Windows

The following runs cover the VM and both Windows targets at `-O0` and
`-O2` for execution. Diagnostics count once per edition and target.
The separate cl column measures agreement with the fixture expectations.

| Change | Files | VM | Windows GNU | Windows MSVC | cl matched / attempted |
| --- | ---: | ---: | ---: | ---: | ---: |
| Header namespace lookup, `88033ee7` | 10 | 57/57 | 57/57 | 57/57 | 27/30 |
| Braced copy sources, `5e852583` | 14 | 72/72 | 72/72 | 72/72 | 42/42 |
| Deducing braced sequences, `ef28d929` | 21 | 102/102 | 102/102 | 102/102 | 54/63 |

For the last group, cl rejected three programs using overloaded
function, member and function template names in each edition. The
C++20 runs with GCC 14 and Clang 19 agreed with the cfcpp outcomes.
The tests also require diagnostics for conflicting types, incompatible
elements and narrowing after deduction. See the
[implementation notes](status.md#braced-parameters-and-auto-lists).

## Constant objects, lifetime and template arguments

The following are targeted checks from successive Windows builds. Each
cfcpp column includes the applicable C++20, C++23 and C++26 cases at
`-O0` and `-O2` for execution and one check per diagnostic case. The
separate cl run compares one result per file and edition against the
same expectations. It does not contribute to any cfcpp total.

| Change | Files | VM | Windows GNU | Windows MSVC | cl matched / attempted |
| --- | ---: | ---: | ---: | ---: | ---: |
| Template template arguments, `0d7dd35d` | 81 | 402/402 | 402/402 | 402/402 | 171/243 |
| Default initialization of variable templates, `3b2e0ee6` | 67 | 324/324 | 324/324 | 324/324 | 168/201 |
| Literal types and virtual bases, `56b98276` | 52 | 238/238 | 238/238 | 238/238 | 140/156 |
| Constant destruction, `cface04d` | 77 | 336/336 | 336/336 | 336/336 | 108/231 |
| References to subobjects, `bf09fac3` | 65 | 360/360 | 360/360 | 360/360 | 135/195 |

The 342 files add 25 partial review entries. The 4,980 cfcpp outcomes
span five development builds. The cl runs had 722 matches, 301
differences and three compiler errors. All three errors were C1001 on
the same placeholder template argument case, once per edition. For
constant destruction cl matched all 105 executions and 3 of 126 expected
diagnostics. For reference binding it matched 126 of 165 executions and
9 of 30 expected diagnostics. A difference calls for checking the
source, draft wording, driver mode and implementation independently.

See [constant object evaluation](status.md#constant-objects-and-reference-lifetimes)
for the implementation and remaining limits.

## Variable templates and separate compilation on Windows

Between `26bee246` and `75c81d9e` the inventory gained 225 distinct
sources, including 76 diagnostic cases. The counts below combine only
the new sources at their respective revisions. The harness ran each
executable case at both optimization levels and checked each diagnostic
once per edition. MSVC used one reference configuration per edition.

| Revision | New sources | VM | Windows GNU | Windows MSVC | cl pass / fail / error |
| --- | ---: | ---: | ---: | ---: | ---: |
| `4428b3c8` | 112 | 537 / 537 | 537 / 537 | 537 / 537 | 294 / 42 / 0 |
| `75c81d9e` | 113 | 585 / 585 | 585 / 585 | 585 / 585 | 240 / 93 / 6 |

The six reference errors came from two provider units in all three
editions. MSVC 19.52 rejected the [deduced type](../tests/conformance/cases/templates/units/variable-instantiation-units-deduced.cc)
with C3410 and the [member template](../tests/conformance/cases/templates/units/variable-instantiation-units-memberdef.cc)
with C2945. Clang 19 built and ran all 18 two-unit examples in C++20.
GCC 14 differed on constexpr address identity, a later definition, a
deduced type and thread-local storage. See the [mixed object checks](windows.md#variable-templates-across-objects)
for the ABI evidence.

A separate broader run at `4428b3c8` passed 13,128 observations from 962
sources. It overlaps the table. In the earlier full VM snapshot at
`292efd14`, 90,674 of 90,675 observations passed. The C++26
[indeterminate attribute diagnostic](../tests/conformance/cases/diagnostics/indeterminate-class-name.cpp)
was subsequently fixed at `601ff051`. That snapshot predates both rows.

## Template arguments, member layout and comparison results on Windows

Between `601ff051` and `26bee246` the inventory gained 222 distinct files,
including 28 diagnostic cases. These are focused runs at the corresponding
changes. Each source digest and configuration contributes once. A diagnostic
case runs once per edition and target. Execution cases run at O0 and O2.
The three cfcpp profiles each passed 416 observations per edition. The
independent cl comparison matched 193 of 222 per language mode.

| Tests | Files | VM | Windows GNU | Windows MSVC | cl |
| --- | ---: | ---: | ---: | ---: | ---: |
| Member relationships | 44 | 258/258 | 258/258 | 258/258 | 90/132 |
| Grouped template names and direct initialization | 81 | 453/453 | 453/453 | 453/453 | 231/243 |
| Dependent constant parameter packs | 31 | 156/156 | 156/156 | 156/156 | 63/93 |
| Integer sequences | 17 | 96/96 | 96/96 | 96/96 | 48/51 |
| Comparison results | 18 | 102/102 | 102/102 | 102/102 | 54/54 |
| Enclosing packs in member template parameter types | 31 | 183/183 | 183/183 | 183/183 | 93/93 |
| Total | 222 | 1,248/1,248 | 1,248/1,248 | 1,248/1,248 | 579/666 |

The reference differences include run-time member pointers, unnamed
template parameters, narrowing after pack matching and an out-of-range
signed character sequence length. The fixed `short` versus `int` pack
tests also distinguish GCC 14 and Clang 19. See the
[provided](../tests/conformance/cases/diagnostics/dependent-pack-head-qualified-provided.cpp)
and [requested](../tests/conformance/cases/diagnostics/dependent-pack-head-qualified-expected.cpp)
template heads. Keep those comparisons separate from a standards verdict.

The broader 4,580-observation utility and pack run and the 1,647-observation
comparison run are reported separately. The Windows Release CTest run at
`ef7f63fd` passed 15/15. It predates the last two groups.

## Constructors, separate definitions and class attributes on Windows

The 271 new cases after `d8d98343` include 26 that use a second source
file. Focused runs at the changes below passed 1,330 observations on
each of the VM, Windows GNU and Windows MSVC profiles. C++20 contributed
438 per profile, C++23 contributed 439 and C++26 contributed 453. Each
case and configuration appears once. An independent cl comparison
matched 708 of 791 checks.

| Change | New cases | Passes per cfcpp profile | cl matches / checks |
| --- | ---: | ---: | ---: |
| Out-of-class member templates, `b96f4da3` | 46 | 234 | 138 / 138 |
| Qualified value and direct initialization, `84161f4e` | 37 | 201 | 108 / 111 |
| Empty lists, inherited and template constructors, `2da55903` and `5bd7d92b` | 114 | 581 | 312 / 342 |
| Explicit instantiation of defaulted definitions, `a978303b` | 38 | 195 | 84 / 114 |
| Class-head attributes, `601ff051` | 36 | 119 | 66 / 86 |

For explicit instantiation, cl reported 18 diagnostics at other locations
and accepted 12 negative examples. The separate link checks for these
changes cover 26 pairs of translation units in eight configurations each.
All 208 programs returned the expected value. See [the scope of these
checks](status.md#constructors-and-separate-definitions).

At the earlier frozen revision `4ccd4960` the VM passed 87,346 of
87,352 observations across 19,074 cases. All six failures were in C++26.
Subsequent focused runs checked the fixes to `linalg-bad-dot` and
`linalg-bad-norm` in `8656934a`, and to `adaptor-bind-static-lambda` and
`adaptor-not-closure` in `718c908d`. The frozen result above retains the
original failures.

The native run from the same revision finished all 168,828 observations
across two profiles from 18,497 sources. It reproduced the same six
C++26 failures per profile. On the Microsoft ABI, Windows also blocked
21 executions with WinError 225, seven per edition. These involved
`catch-copy-uncaught`, `unwind-ctorfail`, `adaptor-not-throw`,
`barrier-completion` and `exception-wrap-scalar`. They remain execution
errors and are included in the totals.

| Frozen target at `4ccd4960` | Passed | Failed | Error | Total |
|---|---:|---:|---:|---:|
| VM | 87,346 | 6 | 0 | 87,352 |
| x86_64-windows-gnu | 84,408 | 6 | 0 | 84,414 |
| x86_64-windows-msvc | 84,387 | 6 | 21 | 84,414 |

The separate cl reference run for that revision covered 18,497 cases.
It used the host runner, which labels the target with cfcpp's host
default. The actual reference compiler was cl. Fourteen of the 167
errors reached the 90 second timeout. The counts include missing
facilities, differences in diagnostic locations and unreviewed outcomes.

| cl language mode | Matched | Differed | Error | Skipped |
| --- | ---: | ---: | ---: | ---: |
| `/std:c++20` | 12,889 | 1,589 | 21 | 146 |
| `/std:c++23` | 14,039 | 1,680 | 20 | 146 |
| `/std:c++latest` | 14,357 | 3,505 | 126 | 403 |

## Range lookup, specialization and control flow on Windows

The 404 new files between `4ccd4960` and `d8d98343` passed 2,112
observations on **each** of the VM, Windows GNU and Windows MSVC
profiles. Each edition contributed 704 per profile. This combines
focused runs at the listed changes, one result per case and configuration.
It excludes older cases rerun alongside them. The last column is a
separate cl comparison. The module case used cfcpp's own semantic image.

| Change | New files | Passes per cfcpp profile | cl matches / checks |
| --- | ---: | ---: | ---: |
| Range-for binding and semantic module replay, `b6dd2d3f` | 52 | 264 | 153 / 153 |
| Lookup in dependent expressions and range-for, `bc2aee09` | 70 | 381 | 171 / 210 |
| Lambda bodies in template defaults, `718c908d` | 18 | 93 | 42 / 54 |
| Virtual template instantiation, `69749d74` | 65 | 348 | 180 / 195 |
| Reference downcasts, `6273fd86` | 58 | 300 | 165 / 174 |
| Jumps and automatic lifetimes, `4d1d6d9a` | 92 | 468 | 216 / 276 |
| Multibyte state, `a7e96e1f` | 9 | 54 | 21 / 27 |
| Operator specializations, `d8d98343` | 40 | 204 | 120 / 120 |

cl matched 1,068 of 1,209 checks. Differences include the location
of a jump diagnostic (51 checks), lookup in implicit range calls,
discarded statements and selection of a converting constructor for
some reference casts. The reference library lacked the tested
`mbrtoc8` and `c8rtomb` interfaces. Retain the differences for review.
In particular, the point of instantiation for a virtual member used only
by a dispatch table can vary. Destructor specializations after an object
definition and jumps over arrays with nontrivial destruction still need
review against each edition.

A separate check of the Windows Release build at `4d1d6d9a` passed
15 CTest entries. The same build passed 3,580 VM observations around
jumps and lifetimes. Expanded VM checks of the earlier range, lookup and
virtual dispatch changes passed 6,468, 23,793 and 9,712 observations
respectively. Those larger runs overlap this table and one another.

## Windows template instantiation and object lifetime

From `c4e8099f` through `4ccd4960` the inventory grew by 939 case files
and four supporting translation units. The table counts only the new
cases, removing 22 older files from the virtual destructor run and
counting the two sets of member specializations once. Each cfcpp column
entry gives the passes **per target** for the VM, Windows GNU and
Windows MSVC profiles. Executable cases ran at O0 and O2. The last
column uses cl as a separate reference. Builds include adjacent changes.

| Change | New files | Per cfcpp target | cl passes / checks |
| --- | ---: | ---: | ---: |
| Enumeration scope, access and module images, `5c766a9f` | 120 | 570 | 333 / 360 |
| Enclosing packs and nested members, `26d42acb` | 42 | 231 | 126 / 126 |
| Member specializations and storage, `74859b49` | 124 | 618 | 369 / 372 |
| Static members through lambda captures, `9439ae12` | 36 | 183 | 105 / 108 |
| Implicit virtual destructor dependencies, `79a13cfe` | 41 | 219 | 120 / 123 |
| C time records and formatting, `d02eae9f` | 18 | 96 | 54 / 54 |
| Discarded statements and jumps, `6e473fc1` | 126 | 551 | 289 / 365 |
| Explicit casts and pointer conversions, `0edbf934` | 61 | 279 | 135 / 183 |
| Arrays of incomplete classes, `9b4e37fc` | 78 | 390 | 225 / 234 |
| Explicit arguments and base deduction, `1d8dcbd1` | 39 | 219 | 117 / 117 |
| Fixed enum bases, labels and conditions, `1b905a23` | 78 | 384 | 207 / 234 |
| Base conversions and trait viability, `116d12d3` | 64 | 309 | 180 / 192 |
| Final instantiation points, `ebc5c7e5` | 58 | 288 | 174 / 174 |
| Non-deduced template-ids, `0e9327be` | 54 | 279 | 162 / 162 |
| Total | 939 | 4,616 | 2,596 / 2,804 |

The reference differences include 151 observations on negative cases
and 57 on executable cases. The latter group includes failed builds.
Differences include enum access, jumps across conditional statements,
explicit pointer narrowing and conversions through virtual bases.
These results leave the new requirements partial. The
[implementation notes](status.md#template-bodies-and-deduction) describe
the remaining limits.

Two earlier frozen runs provide separate baselines. At `7d4cdbc1`
all 81,557 VM observations from 17,905 sources passed (24,080 in C++20,
26,406 in C++23 and 31,071 in C++26). At `ac555db4` the native run used
16,835 sources. Windows GNU passed 76,090 of 76,090 and Windows MSVC
passed 76,069 of 76,090. Windows reported error 225 on 21 attempted
executions across `catch-copy-uncaught`, `unwind-ctorfail`,
`adaptor-not-throw`, `barrier-completion` and `exception-wrap-scalar`.
Those executions remain errors in the report, seven per edition.

## Windows frontend and library checks through `2485181b`

The frozen `71533a83` build (driver SHA-256 prefix `8829799a276f`) ran
76,904 VM checks on 16,988 files. All passed. Its independent x64
cl 19.52.37032 comparison used the same input snapshot, with 16,411
eligible sources. The reference used `/std:c++20`, `/std:c++23` and
`/std:c++latest`, respectively. The driver host label in the report
does not identify the reference ABI.

| Edition | VM passes | cl passes | cl failures | cl errors | cl skips |
| --- | ---: | ---: | ---: | ---: | ---: |
| C++20 | 22,529 | 10,974 | 1,432 | 20 | 146 |
| C++23 | 24,855 | 12,113 | 1,519 | 21 | 146 |
| C++26 | 29,520 | 12,433 | 3,346 | 123 | 403 |
| Total | 76,904 | 35,520 | 6,297 | 164 | 695 |

Of 2,371 reference failures on diagnostic tests, cl accepted 1,929
negative inputs, diagnosed 261 on another line and 181 in another file.
There were 899 mismatches when executing a reference program. Of the
164 errors, 138 were prerequisite translation unit failures. A reference
difference calls for review of both implementations, the case and the
applicable language or library rules.

The following checks use later builds. Each cfcpp count is the number
of passes **on each** of the VM, `x86_64-windows-gnu` and
`x86_64-windows-msvc`. Each profile passed every scheduled check in
its row. The executable cases ran at both optimization levels. The cl
column counts a separate reference run by edition. The commit identifies
the change under test. Some builds include adjacent fixes.

| Change | Files | Per cfcpp target | cl passes / checks |
| --- | ---: | ---: | ---: |
| Static member access through using-declarations, `8fe16ea2` | 98 | 447 | 264 / 294 |
| Overload sets and converting constructors, `c7b36dc2` | 100 | 504 | 300 / 300 |
| Callback deduction, `bec7bf58` | 118 | 630 | 345 / 354 |
| Static function lvalues and object evaluation, `93f3368b` | 85 | 456 | 153 / 255 |
| Enumerator visibility, `04ee4248` | 53 | 276 | 150 / 159 |
| Classic and ranges sorting, `7d4cdbc1` | 39 | 216 | 117 / 117 |
| Empty array storage, `f6444134` | 22 | 117 | 57 / 66 |
| Anonymous union access, `f9bdd1a1` | 37 | 189 | 105 / 111 |
| Dependent field lookup, `48f5adfb` | 36 | 210 | 90 / 108 |
| Friends and inherited protected names, `aebe7833` | 40 | 201 | 120 / 120 |
| Default argument qualifiers, `b2b17dd9` | 27 | 141 | 75 / 81 |
| Defining type IDs in aliases, `2485181b` | 68 | 321 | 198 / 204 |

For example, the reference rejected `sizeof` and `decltype` of an
earlier parameter in delayed defaults. It accepted an alias of a bare
class template and an alias of `decltype(auto)`. GCC 14, Clang 19 and
cfcpp agreed on the reduced examples. The zero-length array tests also
measure a concrete storage choice. The standard does not prescribe
every aggregate brace shape for a zero-length array. Keep these
observations separate from claims about mandatory behavior.

## Lookup, conversions and thread ownership on Windows

From `71533a83` through `ac555db4` the suite gained 424 files and 25
partial reviews. Each row below used the build for that change. The
middle column counts the same number of observations on **each** of
the VM, Windows GNU and Windows MSVC targets. The cl column counts
independent reference observations, including diagnostic matching.

| Focus | Passed per cfcpp target | cl matched / attempted |
| --- | ---: | ---: |
| Built-in unary and logical operator candidates | 501 | 303 / 306 |
| Default member initializers and local captures | 426 | 204 / 261 |
| Base-clause access | 99 | 54 / 54 |
| Injected names and qualified access | 462 | 279 / 285 |
| Dependent enumerators | 300 | 168 / 168 |
| Non-deduced function pointer components | 231 | 141 / 141 |
| Thread state ownership and failed construction | 111 | 51 / 60 |
| Total | 2,130 | 1,200 / 1,275 |

The filters selected 425 sources, including a pre-existing injected-name
case. GCC 14 and Clang 19 on Linux agreed on the new C++20 reductions.
The cl differences include accepted negative capture cases and rejected
valid conversions. Nine thread checks received the diagnostic in a library
header instead of the expected source. No diagnostic location was relaxed.
A broader thread run passed 504/504 VM and 468/468 GNU observations.
The MSVC target passed 465/468. Windows blocked the three `-O2`
`library/barrier-completion` executions with error 225. These are
environment errors. The broader run overlaps the focused rows.

## Qualified declarations and function templates on Windows

At `7da9651e`, the 61 new qualified-declaration cases passed 327 checks
on each of the VM, Windows GNU and Windows MSVC targets. The independent
cl run matched all 183 expectations. An overlapping VM selection passed
5,866 checks. The driver, IR, translation and module run passed 362 of
363 tests, with one skip because file links were unavailable.

At `9347776e`, 52 additional cases cover fixed void aliases, dependent
parameters and direct binding of function references. Each of the three
targets passed 270 checks across all editions, including O0 and O2 for
execution. These results use compiler SHA-256 prefix `b7602ac2ad4a`.
The cl reference matched 141 of 156 expectations. It accepted five
negative cases in all three modes. In each, a dependent type became
void through substitution. See the `template-empty-void-dependent-`
cases for a member alias chain, decltype, a member template, a function
type alias and a typedef. GCC 14 and Clang 19 rejected all five in
C++20 mode. The tests retain the [nondependent parameter rule](https://timsong-cpp.github.io/cppwp/n4950/dcl.fct).

These are targeted runs. The full matrices below use earlier snapshots.

## Windows checkpoints before and after the target rename

All figures in this section identify the snapshot that ran. Test sets
overlap. Each executable case ran at O0 and O2 on cfcpp. A reference
observation covers one edition and case.

| Snapshot and result | C++20 | C++23 | C++26 | Total |
| --- | ---: | ---: | ---: | ---: |
| `84963844` GNU ABI pass | 19,387 | 21,621 | 26,071 | 67,079 |
| `84963844` MSVC ABI pass | 19,380 | 21,614 | 26,064 | 67,058 |
| `84963844` MSVC ABI execution error | 7 | 7 | 7 | 21 |
| `4e9cae44` VM pass | 21,569 | 23,895 | 28,560 | 74,024 |
| `4e9cae44` cl reference pass | 10,474 | 11,612 | 11,929 | 34,015 |
| cl reference mismatch | 1,382 | 1,471 | 3,298 | 6,151 |
| cl reference error | 21 | 21 | 126 | 168 |
| cl reference skip | 146 | 146 | 403 | 695 |

The native run covered 15,064 sources. Both targets passed 8,609
translation and 1,582 verification checks. The GNU profile executed
56,888 cases and the MSVC profile executed 56,867. The remaining 21
encountered WinError 225 at launch in the same five cases as the
[earlier native run](#complete-vm-windows-and-reference-runs-at-231fccb7).
There were no mismatches or skips. The report marked 72 observations
with restricted link creation. These checks give no evidence for the
inaccessible operations.

The VM run covered 16,439 sources, with 63,052 executions, 9,390
translation checks and 1,582 verification checks. All passed. The
separate MSVC 19.52 reference used 15,862 sources and recorded 41,029
observations. Mismatches include 894 execution results. Errors include
138 prerequisite unit failures. The runner recorded 14 timeouts with a
120-second limit. Each discrepancy needs a check against the applicable
wording and target library.

At `3d113bbb` all 15 Windows CTest entries passed in an x64 Developer
PowerShell. These include independent modules, the new CMake client,
native CRT tests and mixed compiler links. Separate driver, IR, translation
and backend tests reported 118 tests with 13 skipped subtests.
The conformance runner's own tests reported 79 tests with one skip.
The driver also read artifacts generated at `eaa67087` using the previous
target label. Both module formats, an ODR index and a linked IR program
were checked in the matching and conflicting profiles.

The GCC 14 build of `3d113bbb` under WSL passed the driver, IR,
translation and backend suites (118 tests with 19 skipped subtests).
A Linux Make client returned 42 on a clean build, 42 on a no-op build
and 44 after changing a transitive header in each edition. Only the
dependent object changed. Linux CMake and Ninja were unavailable.
The Windows CMake result above used the installed Windows tools.

### Windows SDK interoperability

The changes at `d4f2cd66` cover COM identifiers and header conflicts.
The [real SDK client](../tests/abi/windows_sdk.cpp) ran in both include
orders at O0 and O2 on the two Windows x64 targets for all three
editions, for 24 successful executions. All four cl reference runs used
C++20. A separate UUID client passed 24 mixed-object runs. It used
`/std:c++20` for the C++20 peer and `/std:c++latest` for the other two.
These extension and application tests are outside the standard inventory.
The [three-stage rebuilds](windows.md#three-successive-windows-builds)
at `1afa9c7e` also have a separate denominator of 160 sources per stage.

### Lambda lookup and cast notation

The lambda name binding checks at `5aea4914` exercise parameters with
the same spelling as an outer type, unevaluated references to enclosing
locals, capture access and declared types. The 29 cases passed 486
observations across the VM and both Windows targets, plus 87 reference
checks with cl. In particular the compiler can again translate the
preprocessor's lambda that names a parameter `path`.

At `aaf3cc9c`, 34 cast notation cases passed 522 cfcpp observations.
MSVC matched 96 of 102 reference checks. The group includes direct
storage identity, address adjustment through a private base, conversion
to references and attempts to bind to a temporary. The correction also
affects the C++26 temporary-return check in SDK headers.

## Function declarations and language linkage

These runs used C++20, C++23 and C++26. Each executable example ran
at O0 and O2 on cfcpp. Negative examples required the specified code
and source location. The MSVC column has one observation per edition.

| Change | Files | VM | Windows x64 | Microsoft ABI | MSVC |
| --- | ---: | ---: | ---: | ---: | ---: |
| C linkage across scopes, `d02aadb0` | 87 | 441/441 | 441/441 | 441/441 | 168/261 |
| Function typedefs and declarators, `c18b78f0` | 86 | 414/414 | 414/414 | 414/414 | 246/258 |

The first row includes 360 executions and 81 diagnostics per target.
MSVC differed at translation in 90 runs and execution in three. Lookup
can find two declarations for one C function. Overload resolution counts
that function once, then checks which declarations supplied any required
default arguments. [N4950 over.match.best.general](https://timsong-cpp.github.io/cppwp/n4950/over.match.best.general)
illustrates the conflicting scopes. GCC and Clang also accepted some
ill-formed calls in which both defaults have the same spelling.

The second row includes 312 executions and 102 diagnostics per target.
GCC 14 and Clang 19 agreed on the 86 source examples. MSVC accepted
four negative cases per edition, involving a repeated cv-qualifier,
a qualified function as an unnamed parameter, a cv-qualified void
parameter and a parameter that became void on instantiation.

## Member instantiation and assignment on Windows

The following focused runs used a Release build with MSVC 19.52.
Each cfcpp column combines C++20, C++23 and C++26. Executable cases
run at O0 and O2 and diagnostics run once per edition. The reference
uses one configuration per edition.

| Change | Files | VM | Windows x64 | Microsoft ABI | MSVC reference |
| --- | ---: | ---: | ---: | ---: | ---: |
| `49d4b132` member classes and declaration matching | 183 | 888/888 | 888/888 | 888/888 | 495/549 |
| `73f23b07` instantiation of constructors and members | 125 | 627/627 | 627/627 | 627/627 | 375/375 |
| Implicit assignment and qualified calls | 113 | 624/624 | 624/624 | 624/624 | 324/339 |
| `46e4457a` nested member template definitions | 34 | 177/177 | 177/177 | 177/177 | 102/102 |
| `46e4457a` qualified base paths | 53 | 291/291 | 291/291 | 291/291 | 156/159 |

For the first group, MSVC accepted eight negative cases, diagnosed
three at other locations and rejected seven positive cases per edition.
GCC 14 and Clang 19 matched the C++20 expectations for both of the
first two groups. At `49d4b132` a broader VM run passed 24,152
observations from 4,957 files. These counts overlap.

The assignment tests exercised calls, member addresses, deletion,
overload hiding and propagation of subobject exceptions. The run used
the frontend from `b39cb351` before the final module image changes.
In each edition MSVC accepted a private using-declaration chain and
rejected four cases taking the address of an inherited assignment via
the derived class. Directly naming the base operator worked in the
[DLL tests](windows.md#rebuilding-and-running-module-tests). The
[module tests](../tests/modules.py) exercise private access and deleted
operators with no provider source available. The independent native
client and interface used separate compilation at C++20.

In each language mode MSVC accepted the [ambiguous qualification](../tests/conformance/cases/diagnostics/qualified-subobject-ambiguous.cpp)
that both GCC 14 and Clang 19 rejected in C++20. The qualifier names
the repeated base itself. Qualifying through either intermediate class
instead gives a [unique receiver](../tests/conformance/cases/language/qualified-subobject-two-bases.cpp).
A separate unresolved comparison concerns the first qualifier after
`this->` when an injected dependent base name also names a different
type in the enclosing scope. The [lookup context](https://timsong-cpp.github.io/cppwp/n4950/basic.lookup.qual)
and [current instantiation](https://timsong-cpp.github.io/cppwp/n4950/temp.dep.type)
both matter. Comparisons on an unrelated dependent object also differ
between GCC and Clang.

## Further frozen runs

| Revision and target | Files | C++20 | C++23 | C++26 | Passed / scheduled |
| --- | ---: | ---: | ---: | ---: | ---: |
| Headers at `bf87f0ac`, Windows VM | 15,474 | 19,950 | 22,276 | 26,942 | 69,168 / 69,168 |
| `952e37fc`, Windows VM | 15,641 | 20,233 | 22,559 | 27,225 | 70,017 / 70,017 |
| `437540da`, x86-64 Linux under WSL | 15,205 | 19,635 | 21,869 | 26,319 | 67,823 / 67,823 |
| `46e4457a`, x86-64 Linux under WSL | 16,062 | 21,087 | 23,321 | 27,770 | 72,178 / 72,178 |
| `1afa9c7e`, stage 1 Microsoft ABI compiler, VM outside the library suite | 8,393 | 11,460 | 12,225 | 13,920 | 37,605 / 37,605 |

The first two rows cover the complete VM suites of their respective
snapshots. The first uses compiler SHA-256 prefix `3e5b318412a9` with the
corrected headers. The next VM run includes 59,826 executions, 8,609
translation checks and 1,582 verification checks. The earlier Linux run used
a GCC-built compiler and includes 57,530 executions, 8,711 translation
checks and 1,582 verification checks. An earlier Linux run had 385
failures across 74 files. With the same binary and only the corrected
`counted_iterator`, `common_iterator` and `move_iterator` headers,
all 385 failed configurations passed. At `46e4457a`, the Linux report contains 61,098
executions, 9,498 translation checks and 1,582 verification checks.
The separate stage 1 result
covers the compiler built by cfcpp and includes 30,422 VM executions.
The rows use different snapshots and have overlapping test inputs.

## Elaborated type specifiers on Windows

At `ffaa91bc`, 130 new cases passed 528 executions and 126 diagnostic
checks on each of the VM and both Windows targets. The selection
covers [new class names](status.md#elaborated-type-specifiers), prior
declarations, aliases and lookup in dependent and non-dependent bases.
A separate VM selection of 1,403 existing files passed 6,737 checks.
CTest passed 14/14, including the 263 module tests.

MSVC 19.52 matched 345/390 observations on the new cases. In all three
modes it accepted an [alias in a base class](../tests/conformance/cases/diagnostics/elaborated-tag-base-alias.cpp)
as a class-name and rejected a [new tag in a local class](../tests/conformance/cases/language/elaborated-tag-local.cpp).
GCC 14 and Clang 19 agreed with the expected results for the 130
C++20 reductions. Unresolved cases include member classes defined
outside a class template and some uses of incomplete return types.

## Friend templates and C callbacks on Windows

At `e7a5d736`, the 91 new friend function template tests passed 384
executions and 81 diagnostic checks on each of the VM and both Windows
targets. They exercise the identity of the primary template across
parameter renaming, argument-dependent lookup, overload sets, enclosing
class template arguments, defaults and exception specifications. Another
361 existing files passed 4,596 observations across these targets.

MSVC matched 225 of the 273 new reference observations. Two of the
diagnostics deserve particular attention. The tests reject a friend
definition providing a default template argument when another declaration
is reachable [before](../tests/conformance/cases/diagnostics/friend-primary-function-prior-default.cpp)
or [after](../tests/conformance/cases/diagnostics/friend-primary-function-after-default.cpp)
the definition. Both GCC 14 and Clang 19 accepted the C++20 reductions.
The tests follow [temp.param in N4861](https://timsong-cpp.github.io/cppwp/n4861/temp.param)
and [N5050](https://timsong-cpp.github.io/cppwp/n5050/temp.param).

At `ccbd5313`, 107 qualified friend template cases passed 384 executions
and 129 diagnostic checks per target. A separate selection of 494 older
files passed 6,681 checks in all. MSVC matched 267/321 new observations.
GCC 14 and Clang 19 accepted two C++20 examples calling for diagnostics.
In [one](../tests/conformance/cases/diagnostics/friend-qualified-primary-hidden.cpp)
the earlier declaration is a hidden friend. In the
[other](../tests/conformance/cases/diagnostics/friend-qualified-primary-ambiguous.cpp)
the corresponding declarations have two distinct target scopes. The
tests follow the [lookup rule for qualified friends](https://eel.is/c++draft/dcl.meaning.general).

At `b2890ee2`, 21 files covering `qsort` and `bsearch` passed 106
executions and ten diagnostic checks per target. They include throwing
and nested callbacks, padded records, active union members, and a search
key whose type differs from the elements. MSVC matched 62/63. Its
provisional C++26 mode accepted a [conversion to a mutable pointer](../tests/conformance/cases/library/c-algorithm-search-const.cpp)
when the base was const. Compare [N4950](https://timsong-cpp.github.io/cppwp/n4950/alg.c.library)
with the const-preserving overload in [N5050](https://timsong-cpp.github.io/cppwp/n5050/cstdlib.syn).

## Class scope and qualified calls on Windows

Six focused runs between `cd186108` and `437540da` covered 308 new files.
Each target passed 1,338 executions and 255 diagnostic checks across
the three editions. The MSVC column counts one check per file and mode.
The cfcpp columns include both optimization levels for executables.

| Selection | Files | VM | Windows | Windows MSVC ABI | MSVC 19.52 reference |
| --- | ---: | ---: | ---: | ---: | ---: |
| Imported class and parameter bindings | 73 | 438/438 | 438/438 | 438/438 | 162/219 |
| Defaults, layout and bit-fields | 35 | 141/141 | 141/141 | 141/141 | 66/105 |
| Type hiding and qualified lookup | 59 | 270/270 | 270/270 | 270/270 | 171/177 |
| Qualified friends and specializations | 62 | 294/294 | 294/294 | 294/294 | 177/186 |
| Enclosing fields | 49 | 276/276 | 276/276 | 276/276 | 144/147 |
| Qualified operator calls | 30 | 174/174 | 174/174 | 174/174 | 90/90 |

MSVC matched 810 of 924 observations. Among the differences, it
accepted a friend declared through a [using-directive](../tests/conformance/cases/diagnostics/friend-function-nomination.cpp)
and a [bit-field operand of sizeof](../tests/conformance/cases/diagnostics/enclosing-field-bit-size.cpp).
It rejected [friend deduction against an lvalue reference](../tests/conformance/cases/templates/friend-function-forwarding.cpp).
GCC 14 and Clang 19 agreed with the expected outcomes for these three
examples in C++20. A separate run of 288 existing friend-related files
passed 3,555 observations across all three cfcpp targets.

## Complete VM, Windows and reference runs at `231fccb7`

The VM passed 64,067 observations from 14,437 sources with no skips.
These include 55,150 executions, 7,335 translation checks and 1,582
verification checks. This snapshot predates the class lookup changes
above. The MSVC comparison used 13,860 applicable files and a
90-second timeout. The reference runner schedules one attempt per
source and edition, including its provisional C++26 mode.

| Outcome | C++20 | C++23 | C++26 | Total |
| --- | ---: | ---: | ---: | ---: |
| cfcpp VM pass | 18,261 | 20,570 | 25,236 | 64,067 |
| MSVC pass | 8,861 | 10,017 | 10,336 | 29,214 |
| MSVC mismatch | 994 | 1,065 | 2,890 | 4,949 |
| MSVC error | 20 | 20 | 125 | 165 |
| MSVC skip | 146 | 146 | 403 | 695 |

The reference differences included 834 execution mismatches.
Of the errors, 135 came from prerequisite units and 15 were timeouts
in five thread-exit tests. A second C++20 experiment ran those five
programs with each combination of `/MD`, `/MT`, `/Od` and `/O2`.
Only two of 20 attempts returned 42 within 12 seconds. The behavior
varied with timing. The original results and test expectations stand.

The two Windows targets each scheduled 61,129 observations on the
same 13,860 applicable files at levels 0 and 2. Both passed 7,335
translation checks and 1,582 verifications. There were no skips.
The following totals include these checks.

| Target and outcome | C++20 | C++23 | C++26 | Total |
| --- | ---: | ---: | ---: | ---: |
| `x86_64-windows-gnu` pass | 17,415 | 19,632 | 24,082 | 61,129 |
| `x86_64-windows-msvc` pass | 17,408 | 19,625 | 24,075 | 61,108 |
| `x86_64-windows-msvc` execution error | 7 | 7 | 7 | 21 |

All 21 errors were Windows refusing to launch an executable (WinError
225). The five files and optimization levels repeated across editions.
In 72 native filesystem observations the host denied symbolic link
creation. Keep these limitations separate from the MSVC reference data.

## Class template constraints and aliases on Windows

The [inventory](../tests/conformance/README.md#standards-inventory)
at `bf87f0ac` contains 15,474 independent test files. Of 869 reviewed
requirements, 140 are marked implemented and 729 partial. The following
counts describe the examples and the draft labels they cite. Each file
can apply to more than one edition.

| Edition | Applicable sources | Distinct labels cited / indexed |
| --- | ---: | ---: |
| C++20 | 11,481 | 1,556 / 2,464 |
| C++23 | 12,754 | 1,779 / 3,003 |
| C++26 | 15,368 | 2,140 / 3,460 |

At `406654dc`, 172 sources exercised ordering with parameters of the
enclosing template. Each of the VM and the two Windows profiles passed
306 executions and 207 translation checks. At `3dd59cec`, another
95 sources exercised [member aliases](modules.md) with 456 executions
and 57 translation checks per target. Repeating the latter checks after
removing the provider sources produced the same results. The consumers
used only semantic images, linked with provider CFIR on the VM or COFF
objects on Windows. Both sets used O0 and O2 for executions.

MSVC 19.52 agreed on 270 of 285 observations in the second selection.
It accepted five negative cases in all three modes, including two
[distinct enclosing parameters](../tests/conformance/cases/diagnostics/module-member-map-alias-position.cpp)
bound to the same type. GCC 14 and Clang 19 rejected those cases in
C++20 mode.

At `362dca8a`, 61 files exercised abstract declarators in constraints.
The VM and both Windows profiles each passed 276 executions and 45
diagnostics. A wider VM check passed 23,571 observations from
5,858 sources, with some overlap. GCC 14 and Clang 19 agreed with
all 61 in C++20. MSVC 19.52 agreed on 171 of 183 observations
across three editions. In each mode it
accepted two negative cases with a fixed argument or element type and
reported ambiguity for pointers to [array](../tests/conformance/cases/templates/constraint-declarator-member-array.cpp)
and [function](../tests/conformance/cases/templates/constraint-declarator-member-function.cpp)
members.

At `d15fd097`, 97 more files covered the current instantiation and
class packs in aliases. Each of the three cfcpp targets passed 432
executions and 75 diagnostic checks. In C++20 Clang 19 agreed on all
97 and GCC 14 on 96. GCC accepted the [parenthesized constant](../tests/conformance/cases/diagnostics/constraint-current-parenthesized.cpp).
The [current instantiation rules](https://timsong-cpp.github.io/cppwp/n5050/temp.dep.type)
distinguish `X<(N)>` from `X<N>` in this example.
MSVC 19.52 matched 108 of 291 expectations. In each mode it accepted
18 negative cases, reported ambiguity for 41 positive cases and reported
C7752 on one positive case and at an unexpected location on one negative
case. The two Windows target runs use cfcpp for overload resolution.

At `171b09aa`, 223 files exercised static members, unevaluated
operands, array defaults and lambda expressions. Each of the three
targets passed 828 executions and 255 diagnostic checks, with 361
observations per edition. The selection included two existing module
programs for [array bounds](../tests/conformance/cases/modules/semantic-mapped-array.cpp)
and [generic lambdas](../tests/conformance/cases/modules/semantic-template-lambdas.cpp).
The [independent compilation check](windows.md#rebuilding-and-running-module-tests)
overlaps this selection.

GCC 14 and Clang 19 each matched the 221 new cases in C++20. MSVC
19.52 matched 372 of 663 observations across the three modes. For
the first 159 cases, in each mode it ran 72 positives, reported
13 expected diagnostics, accepted 48 negatives and reported C2668
on 26 positives. For the next 62 it ran all 38 positives and diagnosed
the [dependent array](../tests/conformance/cases/diagnostics/module-projected-dependent-array.cpp).
It accepted the other 23 negative cases, including a [captureless
lambda](../tests/conformance/cases/diagnostics/constraint-closure-bare.cpp)
defined in the class template.

At `656f6419`, 208 files exercised lookup during a class template
definition, earlier explicit and partial specializations, nested
injected names and [default template arguments](../tests/conformance/cases/templates/definition-default-type.cpp).
The VM, `x86_64-windows-gnu` and `x86_64-windows-msvc` each passed all
973 observations. Each target ran 698 executables at O0 or O2
and checked 275 diagnostics, including the marked source lines.
The totals by edition were 313 in C++20 and 330 in each later mode.

MSVC 19.52 matched 515 of 624 observations. Across the first 184 files
it accepted 27 negative cases, rejected 36 positive cases and returned
an unexpected value in nine runs. In the remaining 24 files it matched
all 26 diagnostics and nine of 46 executions. The reference rejected
the [default function argument](../tests/conformance/cases/templates/definition-default-parameter.cpp)
in all three modes. It also rejected 17 defaults in both later modes
that cfcpp treated as complete-class contexts under
[N4950](https://timsong-cpp.github.io/cppwp/n4950/class.mem.general#7)
and [N5050](https://timsong-cpp.github.io/cppwp/n5050/class.mem.general#10).
GCC 14 and Clang 19 each matched all 208 expectations in C++20.
On the 24 default argument cases, each matched seven expectations
in each later mode and rejected the same 17 template defaults.
This is an interpretation of the edition-specific wording. Further
review of the [instantiation point](https://timsong-cpp.github.io/cppwp/n4950/temp.point#4)
for non-dependent specializations is warranted.

Across five focused runs from `8a51638c` through `bf87f0ac`, 450 new
sources exercised exception specifications, comparison results,
corresponding friend declarations, class completion and the scope of an
imported class template. Each target passed 743 checks per edition with
the compiler and headers from the corresponding run. MSVC used the same
450 sources, once per language mode.

| Tool and target | Executions passed | Diagnostic checks passed | All observations passed |
| --- | ---: | ---: | ---: |
| cfcpp VM | 1,758 | 471 | 2,229 / 2,229 |
| cfcpp `x86_64-windows-gnu` | 1,758 | 471 | 2,229 / 2,229 |
| cfcpp `x86_64-windows-msvc` | 1,758 | 471 | 2,229 / 2,229 |
| MSVC 19.52 reference | 807 | 249 | 1,056 / 1,350 |

The reference differed during translation in 252 cases and at execution
in 39. Three further attempts to build the interface for
[an imported friend with a parameter in its exception specification](../tests/conformance/cases/modules/semantic-class-scope-parameter-friend.cpp)
stopped with C3878. The reference totals include these errors.
For example, MSVC diagnosed the [reordered constraint](../tests/conformance/cases/diagnostics/iterator-friend-reversed.cpp)
on a different line. A reference mismatch alone does not settle which
implementation follows the standard.

## Constrained special members and immediate signatures

At `231fccb7`, 245 additional files covered constrained special members,
pack substitution and C++26 signatures involving reflection. The VM and
each Windows profile passed all 951 observations, with 275 in each of
C++20 and C++23 and 401 in C++26. Each profile ran 752 executions at O0
and O2 and checked 199 diagnostics. See the [Windows module
runs](windows.md#rebuilding-and-running-module-tests) for separate
provider and consumer checks on a subset.

MSVC 19.52 agreed with 487 of 502 expectations on the first 172 files at
`5304b426`. The [default argument](../tests/conformance/cases/templates/member-pack-order-argument.cpp)
returned 1 in all three modes. GCC 14 and Clang 19 returned 42 in C++20
and C++23. MSVC reported ambiguity for five C++26 cases involving
[fold-expanded constraints](https://timsong-cpp.github.io/cppwp/n5050/temp.constr.fold).
Of seven C++26 library cases using reflection, three had syntax errors
and four compiler processes exited with code 3221225477.

For the remaining 73 C++26 files at `231fccb7`, MSVC ran four positive
cases successfully and rejected 14 negative cases on the expected line.
It failed to compile 30 positive cases and missed 25 diagnostic locations.
An error on the expected line can result from unrecognized reflection
syntax. These 14 matches alone establish no semantic agreement.

## Complete VM run at `503c59b6`

The Windows x64 host ran all 13,707 sources in the frozen tree. The
VM passed 61,163 observations with no skips, including 52,938 executions
at O0 and O2, 6,643 translation checks and 1,582 verification checks.
C++20 accounted for 17,389 observations, C++23 for 19,698 and C++26
for 24,076. This run predates the later constraint changes.

## Linux regression at `406654dc`

A GCC 14 build under WSL passed all 59,665 observations on
`x86_64-linux` from 13,520 applicable sources. C++20 accounted for
16,969, C++23 for 19,186 and C++26 for 23,510. These included
51,004 executions at O0 and O2, 7,079 translation checks and
1,582 verification checks. A separate POSIX path comparison checked
28,880 pairs at each optimization level.

## Reference comparison at `12f06430`

The Windows x64 reference run used MSVC 19.52, two workers, a 90-second
limit per job and `--reference-only --reference-draft`. The reference
runner schedules one observation per applicable source and edition.
The C++26 column uses the compiler's provisional mode.

| MSVC outcome | C++20 | C++23 | C++26 | Total |
| --- | ---: | ---: | ---: | ---: |
| PASS | 8,044 | 9,201 | 9,477 | 26,722 |
| FAIL | 931 | 1,003 | 2,751 | 4,685 |
| ERROR | 18 | 16 | 45 | 79 |
| SKIP | 146 | 146 | 403 | 695 |

Of the differences, 1,067 accepted a negative case, 371 reported
a diagnostic at another location, 824 differed at execution and
2,423 failed to translate a positive case. Errors include 56 prerequisite
unit failures, 12 timeouts involving notifications or futures at thread
exit, and three compiler crashes on
[constexpr downcasts](../tests/conformance/cases/language/constexpr-downcast.cpp).
The skips include 428 cross-unit ODR checks for which no diagnostic
is required. These outcomes depend on language and library availability,
diagnostic locations and target behavior. Each discrepancy needs separate
review before changing a test or drawing conclusions about conformance.

On the same tree each native target used 12,782 sources.
Each row includes 6,310 translation checks, 1,582
verification checks and 48,578 attempted executions.

| Target | C++20 | C++23 | C++26 | All editions |
| --- | ---: | ---: | ---: | ---: |
| `x86_64-windows-gnu` | 15,958/15,958 | 18,175/18,175 | 22,337/22,337 | 56,470/56,470 |
| `x86_64-windows-msvc` | 15,951/15,958 | 18,168/18,175 | 22,330/22,337 | 56,449/56,470 |
| `x86_64-linux` | 15,958/15,958 | 18,175/18,175 | 22,337/22,337 | 56,470/56,470 |

The Linux run used GCC 14 under WSL. The same 21 Windows launch errors
and 72 denied symbolic link operations documented [below](#matrices-at-fe974738)
recurred. No other Windows observations failed or were skipped.
An earlier Windows VM run at `c266b77b` passed all 57,875 observations
from 13,074 sources.

## Matrices at `fe974738`

The Windows Release compiler built with MSVC 19.52 ran the VM and
both Windows profiles at levels 0 and 2. A separate GCC 14 build of
the same tree ran the Linux target under WSL. The VM used 12,420
sources and each native target used 11,845. Entries count passed
observations out of attempted observations. Each native row includes
5,743 translation checks, 1,582 verification checks and 44,556
attempted executions.

| Target | C++20 | C++23 | C++26 | All editions |
| --- | ---: | ---: | ---: | ---: |
| VM | 15,331/15,331 | 17,639/17,639 | 21,837/21,837 | 54,807/54,807 |
| `x86_64-windows-gnu` | 14,489/14,489 | 16,705/16,705 | 20,687/20,687 | 51,881/51,881 |
| `x86_64-windows-msvc` | 14,482/14,489 | 16,698/16,705 | 20,680/20,687 | 51,860/51,881 |
| `x86_64-linux` | 14,489/14,489 | 16,705/16,705 | 20,687/20,687 | 51,881/51,881 |

Windows prevented 21 Microsoft-profile executions with
[error 225](https://learn.microsoft.com/en-us/windows/win32/debug/system-error-codes--0-499-).
The affected configurations in each edition were
`language/catch-copy-uncaught` at O0, `language/unwind-ctorfail` and
`library/barrier-completion` at O2, and both levels for
`library/adaptor-not-throw` and `library/exception-wrap-scalar`.
These remain errors. All five cases passed at both levels on the
other three targets. Separately, 72 Windows observations recorded
denied symbolic link creation. Those runs do not verify successful
link creation.

## Expanded template arguments on Windows

The checks at `129d3560` and `5ab0b996` cover 66 positive and 18
negative [module](modules.md) cases. The positive cases passed 1,188
observations with provider source and 1,188 more with the provider
removed after compiling its semantic image and object or IR. Each
run covers three editions, three targets (VM and both Windows profiles)
and two optimization levels. All 162 diagnostic checks matched the
expected code and line. MSVC 19.52 independently passed 198 executions
and 54 diagnostic checks using its own module format.

## Subobjects returned by immediate invocations

An [immediate function](../src/front/immediate.cpp) can return a
pointer into a global object or a reference to one of its parts.
The evaluator keeps the subobject bounds, array stride and any
active union path in a relocation. It takes a reference's address
without reading the referenced object. This preserves the difference
between the end of [one row](../tests/conformance/cases/language/immediate-origin-nested.cpp)
and the start of its neighbor during subsequent run-time evaluation.
The VM diagnoses [a read beyond a scalar member](../tests/conformance/cases/vm/immediate-origin-pointer.cpp)
even when the next member occupies that address.

## C++26 pack indexing

Both [pack-index-expressions](https://timsong-cpp.github.io/cppwp/n5050/expr.prim.pack.index)
and [pack-index-specifiers](https://timsong-cpp.github.io/cppwp/n5050/dcl.type.pack.index)
require a converted constant expression of type `std::size_t`. The
[shared check](../src/front/pack.cpp) verifies the edition, performs
the implicit conversion and checks the resulting value against the
pack size. A class index can select a
[conversion function](../tests/conformance/cases/templates/pack-index-rank.cpp).
An explicit-only, ambiguous or inaccessible conversion can make a
[requirement](../tests/conformance/cases/templates/pack-index-requirement.cpp)
unsatisfied. Six edition comparisons cover aliases, member initializers
and pack expressions that previously bypassed the version check.

Clang 19 in C++2c mode returned 42 for all seven new conversion examples
and rejected all eight negative cases. MSVC 19.52 in latest mode and
GCC 14 in C++2c mode rejected even the basic expression syntax in the
control program. These comparisons do not establish support for every
dependent constant expression or complex declarator.

## Composed constraint mappings

The [ordering pass](../src/front/order.cpp) compares the template arguments
in each [parameter mapping](https://timsong-cpp.github.io/cppwp/n5050/temp.constr.atomic).
Nested class and alias arguments use the same [converted value](https://timsong-cpp.github.io/cppwp/n5050/temp.type)
as a specialization, including the deduced type of an `auto` parameter.
A [dependent sum](../tests/conformance/cases/templates/constraint-alias-group.cpp)
substituted for `N` in `2 * N` remains a single operand.
[Removing the grouping](../tests/conformance/cases/diagnostics/constraint-alias-group-distinct.cpp)
leaves the overloads incomparable.

For `int` parameters, MSVC 19.52 and GCC 14 selected the more constrained
overload in the grouped C++20 example. Clang 19 reported ambiguity.
All three rejected the ungrouped comparison. In a separate comparison of
[`auto` arguments with equal magnitudes](../tests/conformance/cases/diagnostics/constraint-deduced-value-type.cpp),
GCC and Clang distinguished `2u` from `2`. MSVC selected a winner.
These controls do not settle every case of [dependent expression equivalence](https://timsong-cpp.github.io/cppwp/n5050/temp.over.link).

## Virtual destruction on Windows x64

Five scalar deletion cases ran 90 times across the three editions, three
targets and both optimization levels. These cover secondary receivers,
implicit overrides, globally qualified delete, explicit destruction and
unwinding. The [mixed test](../tests/abi/msvc_virtual_delete.cpp) separately
ran eight times with directly linked objects and eight with a DLL.

Three [inherited destroying delete](../tests/conformance/cases/language/class-new-destroying-size.cpp)
cases passed 54 executions under the same configurations. The address is
converted to the declaring base while the size still describes the whole
object. The [virtual diamond](../tests/conformance/cases/language/class-new-destroying-shared.cpp)
also returned 42 in C++20 controls with MSVC 19.52 and Clang 19. GCC 14
reported an internal error in `build_if_in_charge` for the reduced
example. Separate cases check ambiguous and inaccessible base conversions.

For [virtual arrays](../tests/abi/msvc_array_delete.cpp), the Microsoft
profile accepts either an ordinary or globally qualified array deletion
request from an MSVC caller. Mixed tests use class-specific allocation
and check the argument to sized deallocation. The [separate provider](../tests/abi/msvc_array_release.cpp)
uses global allocation and leaves the member deallocator to its client.
An unused declaration in a scalar-only program must still link.

The [diamond case](../tests/conformance/cases/language/delete-shared-diamond.cpp)
checks a sized class deallocator inherited through a separate base.
With [multidimensional arrays](../tests/conformance/cases/language/delete-shared-matrix.cpp)
the destructor trace covers every leaf. The [empty array](../tests/conformance/cases/language/delete-shared-empty.cpp)
and [deleted deallocator](../tests/conformance/cases/diagnostics/delete-shared-deleted.cpp)
cases distinguish global selection from ordinary lookup. GCC 14 and
Clang 19 agreed with cfcpp. MSVC 19.52 invoked the class deallocator
on the globally qualified empty path and accepted the deleted member
in the negative case.

For an [abstract class](../tests/conformance/cases/language/abstract-dtor-direct.cpp),
a virtual destructor's implicit exception specification includes virtual
base destructors. A [non-virtual destructor](../tests/conformance/cases/language/abstract-dtor-control.cpp)
of the same abstract class excludes those bases. The distinction in
[except.spec](https://timsong-cpp.github.io/cppwp/n5050/except.spec) also
affects the [override check](../tests/conformance/cases/diagnostics/abstract-dtor-override.cpp).
All nine positive cases passed in 162 runs across the three editions,
VM and both Windows profiles at O0 and O2. Both negative cases gave
the expected diagnostics. In C++20 mode GCC 14 accepted both static
assertions. MSVC 19.52 rejected the virtual case and Clang 19 rejected
the non-virtual control. The [array cleanup test](../tests/conformance/cases/language/abstract-dtor-throw.cpp)
separately checks reverse order and deallocation when a destructor
throws. GCC 14 and Clang 19 returned 42 and MSVC 19.52 returned 2.


Explicit destructor calls accept a [template-id](../tests/conformance/cases/language/dtor-id-dependent.cpp)
and compare the specialization with the selected object type. The
[qualified alias case](../tests/conformance/cases/language/dtor-id-qual-alias.cpp)
retains the lookup scope of the written qualifier. A qualified call on
a [virtual base](../tests/conformance/cases/language/dtor-id-virtual-base.cpp)
adjusts the receiver and suppresses virtual dispatch. The [C++23 rule](https://timsong-cpp.github.io/cppwp/n4950/expr.prim.id.qual)
also rules out a direct `decltype` qualifier before the destructor name.
The [scalar tests](../tests/conformance/cases/language/dtor-id-scalar-value.cpp)
exercise pseudo-destructors on glvalues and prvalues. The checked VM
does not track the lifetime of an individual bit-field within a shared
storage unit.

The focused run passed 456 executions and 117 diagnostic checks.
MSVC 19.52 accepted a [mismatched qualified template-id](../tests/conformance/cases/diagnostics/dtor-id-qualifier.cpp)
in C++20 mode. GCC 14 and Clang 19 rejected it. In the
[requires-expression](../tests/conformance/cases/language/dtor-id-requires.cpp)
Clang 19 and cfcpp treated a mismatch as an unsatisfied requirement.
MSVC and GCC rejected the program.
The [base layout test](../tests/abi/msvc_virtual_layout.cpp) checks
addresses, array strides and dispatch through non-virtual bases. In
standalone C++20 tests GCC 14 and Clang 19 agreed with cfcpp for
[trailing empty bases](../tests/conformance/cases/language/empty-base-trailing.cpp)
and [repeated empty types in arrays](../tests/conformance/cases/language/empty-base-distinct-array.cpp).
MSVC 19.52 returned 2 instead of 42 in both controls. The first exposed
different results for the static conversion and runtime cross-cast. The
second put a direct base and an array element of the same type at one
address. Both cases retain the [object model](https://timsong-cpp.github.io/cppwp/n5050/intro.object)
requirements in the inventory.

The [imported structural class](../tests/conformance/cases/modules/semantic-structural-nonagg.cpp)
combines an empty base, a base containing one `int` and one data
member. MSVC 19.52, GCC 14 and Clang 19 placed both bases at offset
zero and measured eight bytes. The Microsoft x64 profile checks the
same size and addresses. The private layout checks twelve bytes and
distinct base addresses. Both checks also verify that the member
function in the separately compiled provider reads the same fields.

The [shared-base tests](layout.md#virtual-base-class) compare access
through both arms, copy and move operations, a sliced object, packed
arrays and a derived class that adds a virtual base before an inherited
one. C++26 adds a [constant array](../tests/conformance/cases/language/virtual-base-outer-constexpr.cpp)
and a [constant object](../tests/conformance/cases/language/virtual-base-slot-constexpr.cpp).
These exercise language semantics separately from mixed-object ABI tests.

The [construction test](../tests/conformance/cases/language/virtual-base-poly-earlier.cpp)
puts a shared root before the arm that overrides its function. The
[C++26 constant version](../tests/conformance/cases/language/virtual-base-poly-phase-rtti.cpp)
also checks the dynamic type during construction. The VM resolves a
signed adjustment within the allocation and validates the requested
class against the active object. Materializing a static initializer
now records the result type or array stride before construction starts.

For ordinary C++20 inheritance, MSVC 19.52, GCC 14 and Clang 19
all returned 42 for [virtual dispatch](../tests/conformance/cases/language/constant-result-dispatch.cpp),
an [array](../tests/conformance/cases/language/constant-result-array.cpp),
a [dynamic cast](../tests/conformance/cases/language/constant-result-cast.cpp)
and a [static downcast](../tests/conformance/cases/language/constant-result-downcast.cpp)
during constant initialization. All three rejected a
[downcast to an unrelated object](../tests/conformance/cases/diagnostics/constant-result-unrelated.cpp).

The [runtime cast rules](https://timsong-cpp.github.io/cppwp/n5050/expr.dynamic.cast)
depend on subobject identity. A [shared root](../tests/conformance/cases/language/rtti-virtual-visible.cpp)
can be public along a different path, while [distinct roots](../tests/conformance/cases/language/rtti-virtual-repeated.cpp)
can make a target ambiguous. MSVC 19.52, GCC 14 and Clang 19 agreed
on these C++20 tests. The [empty tail](../tests/conformance/cases/language/rtti-virtual-empty-tail.cpp)
case separately requires a cross-cast and a direct base conversion to
agree. GCC and Clang returned 42. MSVC returned 1. The Microsoft x64
profile preserves the direct base address in both operations.

## Class initialization on Windows x64

These focused runs covered the VM, `x86_64-windows-gnu` and
`x86_64-windows-msvc` across the three editions. Each passing total
includes translation checks as well as execution at both optimization
levels. The sources and configurations overlap.

| Focus | Sources | Passing observations |
| --- | ---: | ---: |
| Class copy-initialization and overloads | 242 | 3,576 |
| Direct reference binding and converted temporaries | 231 | 2,874 |
| Constructor arguments and special members | 189 | 2,757 |
| Parenthesized aggregates, arrays and list elements | 108 | 1,680 |

One [exception specification case](../tests/conformance/cases/language/defaulted-except-argument.cpp)
tests a base or member whose constructor is declared `noexcept` but
whose omitted argument calls a potentially throwing function. The
[draft rule](https://timsong-cpp.github.io/cppwp/n5050/except.spec)
includes that subexpression in the enclosing implicit constructor's
exception specification. MSVC 19.52, GCC 14.2 and Clang 19 rejected
at least one assertion in this case in C++20 mode. Keep the reference
outcomes separate from the target checks. The matching call with an
explicitly supplied integer argument remains non-throwing.

## Imported template packs and injected names

The Apple Silicon check based on `e0bafc3a` exercised
[template template arguments](../tests/conformance/cases/modules/semantic-ttp.cpp)
in C++20, C++23 and C++26. Each native `-O2` consumer linked and ran
after the provider source was moved away, using only its object and
semantic image. LLVM Clang 21 accepted the provider and consumer in
all three modes. The [module regression](../tests/modules.py) also
rejects malformed pack indices, positions and argument kinds.

Access checks preserve the difference between a
[common primary template](../tests/conformance/cases/templates/injected-base-template.cpp)
and [ambiguous base types](../tests/conformance/cases/diagnostics/injected-base-type.cpp).
[Dependent type lookup](../tests/conformance/cases/templates/member-type-dominance.cpp)
also handles hiding and virtual base dominance. C++26 tests exercise
[reflected template-ids](../tests/conformance/cases/language/reflect-injected-base.cpp),
[empty expansions](../tests/conformance/cases/diagnostics/expand-empty-alias.cpp)
and [contract lookup](../tests/conformance/cases/diagnostics/odr-contract-binding.cpp).

The [output pointer test](../tests/conformance/cases/library/memory-out-ptr-owner.cpp)
checks reset before a foreign call and pointer selection through
`pointer_traits` or an explicit argument. LLVM 21.1.8 libc++ rejected
the explicit `out_ptr<int *>` call for an owner without a deducible
pointer type. See [out.ptr](https://eel.is/c++draft/out.ptr) and
[out.ptr.t](https://eel.is/c++draft/out.ptr.t).

The [vector rollback test](../tests/conformance/cases/library/vector-append-rollback.cpp)
checks storage, capacity and live objects after failed conversions from
a sized range and a single-pass generator. The generator fills spare
slots before forcing repeated growth. A [high reserve hint](../tests/conformance/cases/library/vector-range-capacity.cpp)
does not invalidate existing pointers when the input fits. A throwing
move of a non-copyable original element during relocation remains a limit.

The [condition variable test](../tests/conformance/cases/library/condition-any-expired-notify.cpp)
checks an expired deadline with a notification during unlock.
The [stream buffer test](../tests/conformance/cases/library/istream-copy-advance.cpp)
distinguishes output insertion from source advancement when the latter
throws. Both ran natively at `-O2` in C++26, as did vector rollback,
member pointer ranking and definition-time ADL. Each returned 42.

The broad VM selection passed 9,467 checks across 3,842 sources.
The final arithmetic ADL change landed during that run. The focused
selection on the rebuilt compiler passed 775 checks across 151 sources
at `-O0` and `-O2`. The two selections overlap. All 177 module tests
passed, and the extended saved-index comparison for member contracts
also passed separately.

```sh
python3 tests/conformance/run.py --bin build/bin --targets vm --levels 0 \
  --filter '^(templates|initialization|modules|diagnostics)/|/(contract-|expand-|reflect-|memory-|condition-|istream-|vector-|overload-|lookup-|conversion-)'
python3 tests/conformance/run.py --bin build/bin --targets vm --levels 0,2 \
  --filter '/(lookup-|adl-|odr-member-contract|module-exposure-nested|overload-nearer|reflect-abstract-array|expand-empty-qualified|contract-lambda-|condition-any-expired|istream-copy-advance|semantic-ttp|vector-append-rollback|vector-range-capacity)'
```

The inventory below counts fixtures and distinct draft labels cited
by those fixtures. The VM runs cover selected subsets.
Header acceptance checks translation and IR verification.

| Edition | Fixtures | Labels cited | Headers accepted |
|---|---:|---:|---:|
| C++20 | 8,235 | 1,547 / 2,464 | 124 / 124 |
| C++23 | 9,502 | 1,773 / 3,003 | 134 / 134 |
| C++26 | 11,712 | 2,134 / 3,460 | 144 / 144 |

## Structured binding comparisons on Windows

The [Windows reference driver](../tests/conformance/README.md#validation-boundaries-for-windows-and-darwin)
compared 41 sources from `fc679c93` with MSVC 19.52.37032 for x64.
The VM passed all 86 edition checks. The reference agreed on 67 and
differed on 19. All comparisons finished without tool errors or skips.
The subset includes the binding cases, two overlapping member tests,
a module, vocabulary types and normal termination.

| Edition | MSVC option | `__cplusplus` | VM passes | MSVC matches | Differences |
|---|---|---:|---:|---:|---:|
| C++20 | `/std:c++20` | 202002 | 21 | 17 | 4 |
| C++23 | `/std:c++23` | 202302 | 24 | 20 | 4 |
| C++26 draft | `/std:c++latest` | 202400 | 41 | 30 | 11 |

All three modes showed the following differences.

* [Direct initialization](../tests/conformance/cases/language/binding-array-direct.cpp)
  selects an explicit element constructor. The
  [xvalue case](../tests/conformance/cases/language/binding-array-move.cpp)
  moves the elements. MSVC reported C2440 and C2280 respectively. See
  [N4861, structured bindings](https://timsong-cpp.github.io/cppwp/n4861/dcl.struct.bind).
* [Array qualifiers](../tests/conformance/cases/language/binding-array-qualifiers.cpp)
  checks the corrected deduction rule in
  [CWG 2506](https://cplusplus.github.io/CWG/issues/2506.html).
  MSVC reported C2607.
* MSVC accepted [a binding's own name](../tests/conformance/cases/diagnostics/binding-initializer.cpp)
  as its initializer. The binding hides the outer parameter immediately
  after the identifier list under
  [basic.scope.pdecl](https://timsong-cpp.github.io/cppwp/n4861/basic.scope.pdecl).

The seven further differences in draft mode involved `constexpr`,
`constinit` and packs. They include one error on the pack declaration
instead of the [later redeclaration](../tests/conformance/cases/diagnostics/binding-pack-reuse.cpp).
A corresponding line for a negative fixture does not establish support for
the whole feature. Review the comparison with the same selection using

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^((language|diagnostics)/(no-unique-(result|return-subobject)|binding-.*)|modules/semantic-structured-bindings|library/(optional-bool|expected-(bool|unexpected)|termination-return))$' --json build-win/bindings.json
~~~

## Template parameter scope on Windows

[N4861](https://timsong-cpp.github.io/cppwp/n4861/temp.local) prohibits
redeclaring a template parameter within its scope, including nested
scopes. [N4950](https://timsong-cpp.github.io/cppwp/n4950/temp.local) and
[N5050](https://timsong-cpp.github.io/cppwp/n5050/temp.local) express the
rule in terms of name binding. Compare a
[member function](../tests/conformance/cases/diagnostics/template-shadow-method.cpp)
with a [friend declaration](../tests/conformance/cases/templates/template-shadow-friend.cpp)
using the same spelling. The friend does not bind its name in the class.
A template template parameter has its
[own parameter scope](https://timsong-cpp.github.io/cppwp/n4950/basic.scope.temp).
Its inner names are available for reuse in the next parameter.

The 46 sources matching `template-shadow-*` exercise these rules before
instantiation, including unused templates. The VM passed 136 checks.
MSVC 19.52.37032 matched 61. In each of the three modes it accepted 24
negative cases and diagnosed the
[out-of-class definition](../tests/conformance/cases/diagnostics/template-shadow-out-of-class.cpp)
on a different line. The C++26 comparison uses the draft mode described
above. The checked cases cover declarators recognized by the front end.
They do not establish complete checking of dependent bodies.

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^(templates|diagnostics)/template-shadow-' --json build-win/template-scope.json
~~~

## Exception specifications on pending specializations

A call or [exception query](../tests/conformance/cases/templates/noexcept-rebind-both.cpp)
can instantiate a function template declaration before its definition
is available. When the definition arrives, the front end compares the
two template declarations and retains the exception condition of each
specialization. This preserves a result already evaluated to `false`
and keeps the condition of a [discarded candidate](../tests/conformance/cases/templates/noexcept-rebind-discard.cpp)
unevaluated. An omitted specification and `noexcept(false)` can agree.
[Different predicates](../tests/conformance/cases/diagnostics/noexcept-rebind-conflict.cpp)
still produce a diagnostic. See [exception specifications](https://timsong-cpp.github.io/cppwp/n5050/except.spec)
and [implicit instantiation](https://timsong-cpp.github.io/cppwp/n5050/temp.inst).

## Class template redeclarations

[Linkage](https://timsong-cpp.github.io/cppwp/n5050/basic.link) requires
equivalent heads on declarations of one class template. The comparison
uses the depth and position of each parameter, including an outer name
inside a [nested requires-clause](../tests/conformance/cases/diagnostics/template-head-nested-requires.cpp).
For [constant parameters](../tests/conformance/cases/templates/template-head-dependent.cpp)
it expands supported aliases and ignores top-level cv-qualification.
[Qualification inside a template argument](../tests/conformance/cases/diagnostics/template-head-inner-cv.cpp)
is significant. The [class-key](https://timsong-cpp.github.io/cppwp/n5050/temp.class.general)
can change between `class` and `struct`. A union must remain a union,
including in partial and explicit specializations.

Declaration-only imports compare bound constraint expressions on both
sides of a redeclaration. The [module tests](../tests/modules.py) cover
renaming and a changed predicate after removing the interface source.
This check covers representable heads. It does not decide functional
equivalence of arbitrary predicates or dependent expressions.

## Dependent template template parameters

For [template argument matching](https://timsong-cpp.github.io/cppwp/n5050/temp.arg.template),
deduction records the candidate template before checking its full head.
When binding the parameters in declaration order, cfcpp can then check
`template<T> class F` even if
[the argument for F came first](../tests/conformance/cases/templates/template-bound-deduction.cpp).
A [mixed structural type](../tests/conformance/cases/templates/template-bound-composite.cpp)
such as `Pair<T, X>` takes `T` from the enclosing head and compares `X`
by its position in the inner head. The same check applies to C++26
[variable](../tests/conformance/cases/templates/template-bound-variable.cpp)
and [concept](../tests/conformance/cases/templates/template-bound-concept.cpp)
parameters. General partial ordering with convertible constant parameter
types and arbitrary dependent expressions remains incomplete.

## Explicit variable specializations

At namespace scope an [explicit specialization](https://timsong-cpp.github.io/cppwp/n5050/temp.expl.spec)
binds the primary's arguments when the declaration is seen. This preserves
[lookup in the declarator](../tests/conformance/cases/templates/explicit-variable-qualified.cpp),
applies defaults and diagnoses a repeated definition even when one
spelling [uses an alias](../tests/conformance/cases/diagnostics/explicit-variable-alias.cpp).
A specialization for `42` matches `42u` for an unsigned parameter, but a
[deduced parameter](../tests/conformance/cases/modules/semantic-deduced-variables.cpp)
distinguishes their types. A [reference](../tests/conformance/cases/templates/explicit-variable-const-reference.cpp)
preserves the identity of its referent. Imports reuse the bound arguments
when representing a specialization in the declaration table.
Out-of-class member definitions and cross-module redeclarations still
need coverage.

## Converted constant template arguments

For a scalar constant template parameter, [N4861](https://timsong-cpp.github.io/cppwp/n4861/expr.const)
and [N4950](https://timsong-cpp.github.io/cppwp/n4950/expr.const) exclude
implicit conversions between different floating-point types from the
converted constant expression rules. [N5050](https://timsong-cpp.github.io/cppwp/n5050/expr.const.const)
permits floating-point promotions and exact floating-point conversions.
The [edition test](../tests/conformance/cases/templates/value-floating-exact.cpp)
uses both directions. The [round-trip test](../tests/conformance/cases/templates/value-floating-round-trip.cpp)
also checks subnormal values and a precision loss that is valid in
list-initialization. This comparison covers the compiler's binary32 and
binary64 representations. Other floating formats and NaN payloads need
additional checks.

The [conversion pass](../src/front/conversion.cpp) applies this restriction
after overload selection and [conversion functions](../tests/conformance/cases/templates/value-converted-substitution.cpp).
An implicit integer-to-floating conversion remains invalid in all three
editions. A [null pointer template argument](../tests/conformance/cases/templates/value-converted-constant.cpp)
can use `nullptr`. The implicit conversion from an [integer zero](../tests/conformance/cases/diagnostics/value-zero-pointer.cpp)
is outside the permitted set. Class parameters and braced arguments use
the separate initialization rules in [temp.arg.nontype](https://timsong-cpp.github.io/cppwp/n5050/temp.arg.nontype).

## Floating-point limits on Windows

The [C++20](https://timsong-cpp.github.io/cppwp/n4861/cfloat.syn) and
[C++23](https://timsong-cpp.github.io/cppwp/n4950/cfloat.syn) synopses
include separate decimal conversion widths for all three floating-point
types. [C++26](https://timsong-cpp.github.io/cppwp/n5050/support.limits#cfloat.syn)
adds the C23 header version and special values. The older subnormal
macros and `DECIMAL_DIG` move to
[Annex D](https://timsong-cpp.github.io/cppwp/n5050/depr.c.macros).
The [preprocessor fixture](../tests/conformance/cases/library/cfloat-macros.cpp)
checks that the width macros exist before comparing their values.
An absent macro could otherwise count as zero.

The VM passed all 21 edition checks on nine sources. MSVC 19.52.37032
with the installed headers agreed on 11. The ten differences fall into three groups.

* Three modes lacked `LDBL_DECIMAL_DIG` and differed on the types of
  [long double constants](../tests/conformance/cases/library/cfloat-long-double.cpp).
  Three more checks caught missing width macros in `<float.h>`.
* Draft mode lacked the [C23 version](../tests/conformance/cases/library/cfloat-special.cpp)
  and [signaling NaNs](../tests/conformance/cases/library/cfloat-compat.cpp).
* Two [extended type checks](../tests/conformance/cases/library/stdfloat-limits.cpp)
  require the optional binary32 and binary64 types and their literal
  suffixes. These differences reflect implementation choices.

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^library/(cfloat-|limits-real|fenv-hold|stdfloat-limits|atomic-record-long-double)' --json build-win/float.json
~~~

## Language linkage

The single declaration after a language string has an implicit
`extern` for linkage and definition purposes. In a braced group,
[`int count;`](../tests/conformance/cases/language/linkage-objects.cpp)
can instead define the object. The examples in
[N4861](https://timsong-cpp.github.io/cppwp/n4861/dcl.link),
[N4950](https://timsong-cpp.github.io/cppwp/n4950/dcl.link) and
[N5050](https://timsong-cpp.github.io/cppwp/n5050/dcl.link)
also distinguish C names from class members. Separate namespaces
can introduce [the same C entity](../tests/conformance/cases/language/linkage-namespace.cpp).
The default arguments at each call still come from its own scope.

The comparison covered 33 sources and 99 edition checks. The VM passed
all 99. MSVC 19.52.37032 matched 51. In each mode its translation check
accepted 15 negative cases, including incompatible C declarations and
definitions in different namespaces. It also reported C2894 for
[a member template](../tests/conformance/cases/language/linkage-template-member.cpp).
These checks use the pinned [template rules](https://timsong-cpp.github.io/cppwp/n5050/temp.pre).
[CWG 1463](https://cplusplus.github.io/CWG/issues/1463.html) records
the subsequent change to template language linkage.

Two additional [reflection](../tests/conformance/cases/library/linkage-reflect.cpp)
[tests](../tests/conformance/cases/library/linkage-reflect-internal.cpp)
check C++26 variables, functions and parents. The compiler tracks C
linkage on names. Distinct C and C++ function types with otherwise
identical signatures remain outside this check.

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^(?:(?:diagnostics|language)/linkage-|modules/semantic-c-link$)' --json build-win/linkage.json
~~~

## Destructor completion on Windows

The [return-order test](../tests/conformance/cases/language/destructor-return-order.cpp)
records the destructor body's local object, the elements of a member
array and a base. An explicit return still runs each destructor in that
sequence under [N4861](https://timsong-cpp.github.io/cppwp/n4861/class.dtor),
[N4950](https://timsong-cpp.github.io/cppwp/n4950/class.dtor) and
[N5050](https://timsong-cpp.github.io/cppwp/n5050/class.dtor).
When a member destructor throws, the [remaining subobjects](../tests/conformance/cases/language/destructor-throw-part.cpp)
are destroyed before the handler runs, including through a
[nested object](../tests/conformance/cases/language/destructor-throw-nested.cpp).
See [C++20](https://timsong-cpp.github.io/cppwp/n4861/except.ctor),
[C++23](https://timsong-cpp.github.io/cppwp/n4950/except.ctor) and
[C++26](https://timsong-cpp.github.io/cppwp/n5050/except.ctor).

The VM and MSVC 19.52.37032 each passed all 18 edition checks on the
six sources below. The C++26 reference uses the draft mode above.
[Mixed-object tests](windows.md#dynamic-libraries) additionally check
which side of a call performs the subobject destruction.

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^language/destructor-(return|throw)-'
~~~

## System error conditions

The operating system determines which native codes have a corresponding
portable condition. [N4861](https://timsong-cpp.github.io/cppwp/n4861/syserr.errcat.objects)
keeps unrecognized codes in the system category.
[N4950](https://timsong-cpp.github.io/cppwp/n4950/syserr.errcat.objects)
and [N5050](https://timsong-cpp.github.io/cppwp/n5050/diagnostics#syserr.errcat.objects)
also explicitly map zero to the generic success condition. The tests use
that behavior in all three modes.

The [file](../tests/conformance/cases/library/error-code-system-files.cpp)
and [socket](../tests/conformance/cases/library/error-code-system-sockets.cpp)
tests use the target's native numbers. The [equal-value case](../tests/conformance/cases/library/error-code-system-generic.cpp)
checks how [Windows](windows.md#system-errors) distinguishes two errors
with the same number. No test requires a particular message language.

The VM and MSVC 19.52.37032 each passed all 99 edition checks on the
33 sources below. C++26 uses the reference draft mode described above.

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^library/error-code-'
~~~

## Abbreviated function templates

The equivalence to an ordinary function template in
[N4861](https://timsong-cpp.github.io/cppwp/n4861/dcl.fct),
[N4950](https://timsong-cpp.github.io/cppwp/n4950/dcl.fct) and
[N5050](https://timsong-cpp.github.io/cppwp/n5050/dcl.fct) applies to
redeclarations too. The tests use [both](../tests/conformance/cases/templates/abbreviated-invented.cpp)
[orders](../tests/conformance/cases/templates/abbreviated-written.cpp) and
check a [qualified constructor definition](../tests/conformance/cases/templates/abbreviated-ctor-class.cpp).
The declaration still obeys the rules for
[member templates](https://timsong-cpp.github.io/cppwp/n5050/temp.mem).

In [C++20](https://timsong-cpp.github.io/cppwp/n4861/dcl.spec.auto) and
[C++23](https://timsong-cpp.github.io/cppwp/n4950/dcl.spec.auto), the
`auto` introducing a trailing return type does not itself contribute a
generic parameter. The [fixed callback result](../tests/conformance/cases/templates/abbreviated-trailing.cpp)
checks this in all three editions. The [C++26 wording](https://timsong-cpp.github.io/cppwp/n5050/dcl.spec.auto)
also covers a [placeholder in the trailing return type](../tests/conformance/cases/templates/abbreviated-trailing-auto.cpp).
See [CWG 2476](https://cplusplus.github.io/CWG/issues/2476.html).

The [default argument test](../tests/conformance/cases/diagnostics/abbreviated-default.cpp)
adds a default after a function template declaration. The permission to
add defaults on a later declaration applies to non-template functions
in [C++20](https://timsong-cpp.github.io/cppwp/n4861/dcl.fct.default),
[C++23](https://timsong-cpp.github.io/cppwp/n4950/dcl.fct.default) and
[C++26](https://timsong-cpp.github.io/cppwp/n5050/dcl.fct.default).

The VM passed 157 edition checks on 54 sources. MSVC 19.52.37032 agreed
on 145. In each mode it accepted the late default argument and rejected
three deductions. These involve a [dependent array bound](../tests/conformance/cases/templates/abbreviated-dependent-size.cpp),
a [member in a decltype operand](../tests/conformance/cases/templates/abbreviated-dependent-decltype.cpp)
and a [const member function pointer](../tests/conformance/cases/templates/abbreviated-member-callback.cpp).
With explicit template heads the same three deductions compiled and ran
in all modes. The [control program](../tests/conformance/cases/templates/deduced-parameter-controls.cpp)
combines those checks. MSVC also accepted the late default with an
explicit head. The C++26 comparison uses draft mode.

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^(templates|diagnostics)/abbreviated-'
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^templates/deduced-parameter-controls$'
~~~

## Pointer exception handlers

[Handler matching](https://eel.is/c++draft/except.handle) checks the
static thrown type. A pointer may convert to a public unambiguous
base pointer, gain cv-qualifiers, convert to cv `void*` or lose
`noexcept` on a direct function pointer. Qualification and function
pointer conversions apply to member pointers too. Conversion between
different member classes is excluded. A thrown `nullptr` can initialize
either kind of pointer with the target's null representation.

[CWG 388](https://cplusplus.github.io/CWG/issues/388.html) distinguishes
an exact mutable reference from binding a converted pointer to a const
reference. In the [reference test](../tests/conformance/cases/language/catch-pointer-references.cpp),
a handler for `B*&` must not intercept a thrown `D*`. The next
handler changes the exception object through `D*&`, and rethrow
exposes the changed pointer. MSVC 19.52, GCC 14 and Clang 19 entered
the first handler in C++20. The test retains the corrected rule.

The [separate units](../tests/conformance/cases/language/catch-pointer-units.cpp)
exercise both a virtual and an ordinary adjustment. A [C++26 control](../tests/conformance/cases/language/catch-pointer-constant-array.cpp)
retains the array extent for a qualification conversion. A
[negative test](../tests/conformance/cases/diagnostics/catch-pointer-base-bound.cpp)
rejects access to a neighboring element through a base pointer.
This coverage concerns the cfcpp exception runtime.

## Constructor and destructor function try blocks

A function try block covers initialization in a constructor and
subobject destruction in a destructor. On failure, cleanup precedes
handler entry in [N4861](https://timsong-cpp.github.io/cppwp/n4861/except.ctor),
[N4950](https://timsong-cpp.github.io/cppwp/n4950/except.ctor) and
[N5050](https://timsong-cpp.github.io/cppwp/n5050/except.ctor). The
handler rethrows the current exception on fallthrough. Only a destructor
handler can return from the special member. See
[C++20](https://timsong-cpp.github.io/cppwp/n4861/except.handle),
[C++23](https://timsong-cpp.github.io/cppwp/n4950/except.handle) and
[C++26](https://github.com/cplusplus/draft/blob/n5050/source/exceptions.tex#L660-L668).

The VM passed 96 edition checks on 32 sources. MSVC 19.52.37032
agreed on 82. Four programs gave different results in all three modes.

* The [by-value parameter](../tests/conformance/cases/language/ctor-try-parameter.cpp)
  survived the handler but its destructor ran twice. The parameter has
  a nontrivial destructor, so the latitude for extra temporaries in
  [class.temporary](https://timsong-cpp.github.io/cppwp/n4950/class.temporary)
  does not apply. Making the [parameter immovable](../tests/conformance/cases/language/ctor-try-parameter-immovable.cpp)
  gave one destruction.
* After a [nested handler](../tests/conformance/cases/language/ctor-try-rethrow.cpp)
  finished, the caller caught the inner value 2 instead of the outer 40.
* An [early return](../tests/conformance/cases/language/dtor-try-return.cpp)
  skipped a member destructor. [Falling through](../tests/conformance/cases/language/dtor-try-fallthrough.cpp)
  ran the member destructor and its exception reached the handler.
* The [virtual base](../tests/conformance/cases/language/dtor-try-virtual-base.cpp)
  threw after the intermediate destructor finished. The caller caught
  the exception without the most-derived handler recording its entry.
  The [direct base](../tests/conformance/cases/language/dtor-try-base.cpp)
  case reached both handlers in order.

The remaining two differences were C2131 diagnostics in draft mode
for [constructor](../tests/conformance/cases/language/ctor-try-constant.cpp)
and [destructor](../tests/conformance/cases/language/dtor-try-constant.cpp)
rethrows caught within the same constant evaluation.

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^(language|diagnostics)/[cd]tor-try-'
~~~

## Member function pointers on Windows

The [base conversion](https://timsong-cpp.github.io/cppwp/n4861/conv.mem)
preserves the designated member or a null value. An ambiguous,
inaccessible or virtual base prevents the conversion. The
[reverse conversion](https://timsong-cpp.github.io/cppwp/n4950/expr.static.cast)
can recover the original pointer. A
[function pointer conversion](https://timsong-cpp.github.io/cppwp/n5050/conv.fctptr)
can also discard `noexcept`.

All 36 VM observations passed. On MSVC 19.52, 30 of 36 matched across
C++20, C++23 and the latest draft mode. Each mode accepted a
[conversion through a virtual base](../tests/conformance/cases/diagnostics/member-method-virtual.cpp).
Compiling a [constant call](../tests/conformance/cases/language/member-method-constant.cpp)
with a pointer converted from the second base gave C1001 at the first
assertion. Removing both assertions and calling through the constant
pointer at runtime returned 4. The same call through an ordinary local or
global variable returned 42. The two bases store 2 and 40 respectively.

The [Microsoft profile](windows.md) currently rejects reinterpretations
between different member function pointer representations. This is a
limit on the [round trip](https://timsong-cpp.github.io/cppwp/n5050/expr.reinterpret.cast)
required by the three drafts. The VM and MinGW profiles use the general
representation throughout.

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^(language|diagnostics)/member-method-'
~~~

## Data member pointers on Windows

[Zero-initialization](https://timsong-cpp.github.io/cppwp/n4861/dcl.init)
of a scalar converts the integer literal zero. For a
[member pointer](https://timsong-cpp.github.io/cppwp/n4950/conv.mem)
this produces a null value. Static and thread storage also require
[zero-initialization](https://timsong-cpp.github.io/cppwp/n5050/basic.start.static)
when constant initialization does not apply. A
[trial evaluation](../tests/conformance/cases/library/member-field-trial.cpp)
with an unwritten subobject must not supply a constant image made by
clearing the unknown bits.

The 20 data member cases and an updated
[function pointer array](../tests/conformance/cases/language/member-method-array.cpp)
passed all 59 VM checks. The array compares each pointer with its own
source because [equality](https://timsong-cpp.github.io/cppwp/n5050/expr.eq)
between members from unrelated bases can be unspecified.

MSVC 19.52 matched 31 checks. The following differences were present
in all three modes, including the opt-in draft mode.

* The compiler accepted a [virtual base conversion](../tests/conformance/cases/diagnostics/member-field-virtual.cpp).
* The [constexpr test](../tests/conformance/cases/language/member-field-constant.cpp)
  passed its assertions but returned 80 at runtime. Ordinary global
  pointers produced 42 using the same conversion.
* Null checks failed for [nested arrays](../tests/conformance/cases/language/member-field-nested.cpp)
  in both local and static storage, for both forms of
  [array new](../tests/conformance/cases/language/member-field-new.cpp),
  with [virtual bases](../tests/conformance/cases/language/member-field-bases.cpp)
  and with [partial](../tests/conformance/cases/language/member-field-partial.cpp)
  and [dynamic](../tests/conformance/cases/language/member-field-dynamic.cpp)
  initialization. Initializing the [atomic](../tests/conformance/cases/library/member-field-atomic.cpp)
  explicitly with `nullptr` made that test pass.
* Both [layout predicates](../tests/conformance/cases/library/member-field-layout.cpp)
  returned false for the first members when called on function parameters.
  See the [requirements for member queries](https://timsong-cpp.github.io/cppwp/n4950/meta.member).

The remaining difference was C1083 for the C++26-only
[reflection test](../tests/conformance/cases/library/member-field-reflection.cpp).
The reference installation did not provide `<meta>`.

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^(?:language|library|diagnostics)/member-field-|^language/member-method-array$'
~~~

## Member function templates and explicit object parameters

The [declaration deduction tests](../tests/conformance/cases/templates/member-instance-order.cpp)
match the whole function type under
[N4861](https://timsong-cpp.github.io/cppwp/n4861/temp.deduct.decl),
[N4950](https://timsong-cpp.github.io/cppwp/n4950/temp.deduct.decl)
and [N5050](https://timsong-cpp.github.io/cppwp/n5050/temp.deduct.decl).
Address selection and explicit specializations use the same ordering
of matching function types. In a
[nested specialization](../tests/conformance/cases/templates/member-instance-three-heads.cpp),
each class template being specialized contributes a `template<>`.
A [previously specialized class](../tests/conformance/cases/templates/member-instance-full-class.cpp)
behaves like an ordinary class for its own members. See
[explicit specialization](https://timsong-cpp.github.io/cppwp/n5050/temp.expl.spec).

The [access exemption](https://timsong-cpp.github.io/cppwp/n4950/temp.spec.general)
covers names in template arguments, parameter and return types and
exception specifications. The function body and member specification
retain their normal access checks. The
[qualified friend](../tests/conformance/cases/language/explicit-object-friend.cpp)
names an existing member and grants it access to the private fields of the class
that declares the friend. [CWG 2846](https://cplusplus.github.io/CWG/issues/2846.html)
applies to C++23 out-of-class definitions and explicit instantiations
and specializations with explicit object parameters. Their
[function pointers](https://timsong-cpp.github.io/cppwp/n5050/expr.unary.op)
take the object as an ordinary argument. See also the
[Windows object tests](windows.md).

All 208 VM checks across 73 sources passed. MSVC 19.52 matched 188
of them, including all seven additional controls for argument lookup,
nesting, ordering and instantiation after specialization.

The reference compiler accepted the
[duplicate instantiation](../tests/conformance/cases/diagnostics/member-instance-duplicate.cpp),
[specialization after instantiation](../tests/conformance/cases/diagnostics/member-instance-after.cpp),
[missing definition](../tests/conformance/cases/diagnostics/member-instance-undefined.cpp)
and [exception specification mismatch](../tests/conformance/cases/diagnostics/member-instance-noexcept.cpp)
in all three modes. It also accepted the
[missing object specifier](../tests/conformance/cases/diagnostics/member-instance-object.cpp)
in both applicable modes. Repeating these five compilations with
`/std:c++23 /W4` produced no warnings.
[N4861](https://timsong-cpp.github.io/cppwp/n4861/temp.spec)
does not require a diagnostic for the first two cases.
[N4950](https://timsong-cpp.github.io/cppwp/n4950/temp.spec.general)
and [N5050](https://timsong-cpp.github.io/cppwp/n5050/temp.spec)
limit that exception to mutually unreachable declarations.

In each mode MSVC reported C2248 for the private
[alias](../tests/conformance/cases/templates/member-instance-access.cpp)
and the private
[exception condition](../tests/conformance/cases/templates/member-instance-access-special.cpp).
The corresponding [free function](../tests/conformance/cases/templates/member-instance-access-free.cpp)
and [class specialization](../tests/conformance/cases/templates/member-instance-class-access-special.cpp)
were accepted.

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^(?:(?:templates|diagnostics)/member-instance-|(?:language|diagnostics)/friend-grant-|language/explicit-object-(?:friend|repeat|offset|pointer|user-conversion)$|diagnostics/explicit-object-friend-)'
~~~

## Pragma operators

The preprocessor processes `_Pragma` in the fully replaced token sequence.
An argument can still be [repeated](../tests/conformance/cases/preprocessor/pragma-prescan-repeat.cpp),
[stringized](../tests/conformance/cases/preprocessor/pragma-prescan-stringize.cpp)
or [discarded](../tests/conformance/cases/preprocessor/pragma-prescan-discard.cpp)
before that point. This follows the order of
[rescanning](https://timsong-cpp.github.io/cppwp/n4861/cpp.rescan)
and [pragma processing](https://timsong-cpp.github.io/cppwp/n4950/cpp.pragma.op).
The [operator](https://timsong-cpp.github.io/cppwp/n5050/cpp#cpp.pragma.op)
removes escaped quotes and backslashes before retokenization.
[CWG 3086](https://cplusplus.github.io/CWG/issues/3086.html) extends
prefix removal to UTF-8, UTF-16 and UTF-32 literals in C++26.

The [implementation-defined behavior](https://timsong-cpp.github.io/cppwp/n4950/cpp.pragma)
includes `once` and the [macro stack](windows.md#windows-declarations).
These pragmas work in all three dialects. The
[header unit tests](../tests/modules.py) check the identity of a
restored definition through a second import path.

All 82 VM checks across 28 sources passed. MSVC 19.52 matched 78.
It diagnosed the [missing closing parenthesis](../tests/conformance/cases/preprocessor/pragma-invalid-unclosed.cpp)
at the end of the file in each mode. cfcpp reports the operator's
location. The draft mode rejected the
[Unicode prefixes](../tests/conformance/cases/preprocessor/pragma-utf.cpp)
with C7773.

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^preprocessor/pragma-(?!pack-)'
~~~

## Packed classes on Windows

The [implementation-defined pragma](https://timsong-cpp.github.io/cppwp/n4861/cpp.pragma)
controls [member alignment](windows.md#structure-packing). The tests use
the same settings on the VM and both x64 Windows targets. The numeric
offsets in these tests describe those profiles.

All 69 VM checks across 23 sources passed. MSVC 19.52 matched 66.
The [assignment through a base reference](../tests/conformance/cases/language/packed-copy-assignment.cpp)
copies a base containing one character. The target's following member
has value 40 and the source's has value 11. The implicit assignment
must leave the target member alone under
[N4861](https://timsong-cpp.github.io/cppwp/n4861/class.copy.assign),
[N4950](https://timsong-cpp.github.io/cppwp/n4950/class.copy.assign)
and [N5050](https://timsong-cpp.github.io/cppwp/n5050/class.copy.assign).

MSVC accepted the constant assertion in each mode but returned 13
at run time. Changing the source member to 17 or 79 changed that
result to 19 or 81. cfcpp returned 42 in each mode at both optimization
levels, including with the Microsoft layout that puts the derived
member in the base's tail padding.

~~~powershell
python tests/conformance/run.py --bin build-win/bin --targets vm --levels 0 --reference cl --reference-draft --filter '^(?:preprocessor/pragma-pack-|(?:language|templates)/packed-)'
~~~

## Historical VM run

All 22,901 observations passed in the strict VM run, with no skips or
expected failures. The suite contains 9,375 source files. Each applicable
file counts once per edition and can specify a different outcome in each.
The runner used `-O0` for execution and no optimization level for
translation checks. Of the total, 17,229 were ordinary run cases.

| Mode | Working draft | VM passes | Library cases | Expected frontend diagnostics | Labels referenced / indexed | Headers accepted / listed |
|---|---|---:|---:|---:|---:|---:|
| C++20 | [N4861](https://timsong-cpp.github.io/cppwp/n4861/) | 6,314 | 2,843 | 900 | 1,489 / 2,464 | 124 / 124 |
| C++23 | [N4950](https://timsong-cpp.github.io/cppwp/n4950/) | 7,312 | 3,424 | 1,060 | 1,665 / 3,003 | 134 / 134 |
| C++26 | [N5050](https://timsong-cpp.github.io/cppwp/n5050/) | 9,275 | 4,616 | 1,376 | 2,001 / 3,460 | 144 / 144 |

* Library cases belong to the `library/` directory. Diagnostic cases
  can come from any directory, including the library. The columns overlap.
* Each label counts once if any fixture names it directly. The index
  includes broad headings. One test can cite several labels and exercise
  just one rule in each. These ratios cannot estimate conformance.
* Each header was included twice in isolation and lowered for the VM.
  This checks parsing and IR verification. Templates can still fail on
  instantiation and overloads may be missing.

Run [the inventory commands](../tests/conformance/README.md#standards-inventory)
to regenerate the table inputs and inspect each test mode in
`build/inventory.json`. Use `vm_O0_by_suite` to inspect outcomes by
directory and `modes` to count diagnostic, execution and VM-specific cases.

The `requirements` field linked the [first ten reviewed claims](../tests/conformance/requirements.toml)
to their per-edition expectations and VM outcomes. All linked examples
passed. The [fold example](../tests/conformance/cases/templates/constraint-fold.cpp)
expects an ambiguous call in C++20 and C++23 and a return value of 42
in C++26. Reusing a fixture in several reviews does not add observations
to the table.

After adding specialization tracing and namespace search, a selection
covering templates, modules, lookup and library users passed 3,668 VM
observations across 1,372 files. After refining the diagnostic location,
the build at `24a6bc10` passed 379 VM and 379 arm64 Darwin observations
on 72 files, plus 258 separate `future` observations. These selections
overlap. The full suite was not repeated on that later build.

~~~sh
cases='qualified-function-|/unknown-array-bound|alias-unused-argument|library/trait-(class-deduction|cv-arrays|incomplete-specialization|pointer-layers|referenceable|unknown-array)|^language/(lookup-set|ns-scope)|^templates/(alias-|trait-substitution|constraint-fold)|^library/(meta-|member-pointer-traits|remove-reference-shapes|type-identity-)|^modules/std'
python3 tests/conformance/run.py --bin build/bin --targets vm,host --levels 0,2 --strict --filter "$cases"
python3 tests/conformance/run.py --bin build/bin --targets vm,host --levels 0,2 --strict --filter "$cases" --future
~~~

## Behavior across editions

The [integration programs](../tests/programs/standards) exercise common
library combinations at `-O2`. Each runs under every applicable edition.
All 18 combinations returned 42 on both the checked VM and native arm64
Darwin. Apple Clang 21 with the installed SDK and libc++ reproduced 16.
That installation lacked `<hive>` and `<inplace_vector>`.

| First mode | Examples |
|---|---|
| C++20 | [String keys and hashing](../tests/programs/standards/20-count.cpp), [hex formatting](../tests/programs/standards/20-format.cpp), [sorting and filtering](../tests/programs/standards/20-ranges.cpp) |
| C++23 | [Parsing through expected](../tests/programs/standards/23-parse.cpp), [materializing a view](../tests/programs/standards/23-ranges.cpp), [explicit object parameter](../tests/programs/standards/23-this.cpp) |
| C++26 | [Retaining a hive iterator](../tests/programs/standards/26-hive.cpp), [sorting an inplace_vector](../tests/programs/standards/26-inplace.cpp), [pack indexing](../tests/programs/standards/26-pack.cpp) |

Run `python3 tests/run.py build/bin Source.test_standard_workflows`
to repeat the cfcpp checks. These programs are separate from the
clause-suite counts.

## Fixes from this review

A separate pass at `001080c8` over 270 sources checked the affected features, adjacent
attribute rules and standard module imports. All 773 VM and 667 arm64
Darwin observations passed, including both `-O0` and `-O2` for programs
that run. Translation checks run once per target. The selection overlaps
the full VM suite.

~~~sh
python3 tests/conformance/run.py --bin build/bin --targets vm,host --levels 0,2 --strict \
  --filter 'expected|move-eligible-throw|^(modules/(std|contract-standard)|diagnostics/assume-|language/assume-)|/fallthrough-|/likelihood-|attribute|annotation|indeterminate-'
~~~

* The frontend checks name lookup, conditional-expression syntax and
  conversion to bool in [assumptions](https://timsong-cpp.github.io/cppwp/n4950/dcl.attr.assume).
  The [side-effect test](../tests/conformance/cases/language/assume-condition.cpp)
  checks that no operand code runs. There is no additional optimization
  or runtime detection of a false assumption.
* A [fallthrough](https://timsong-cpp.github.io/cppwp/n4950/dcl.attr.fallthrough)
  must lead to a case or default label in the same switch. The
  [nested counterexample](../tests/conformance/cases/diagnostics/fallthrough-nested.cpp)
  was accepted by the local Clang 24 development build. cfcpp diagnoses
  the transition from the inner switch to the outer default.
* [N4861 likelihood attributes](https://timsong-cpp.github.io/cppwp/n4861/dcl.attr.likelihood)
  restrict repetitions in a single list. [N4950](https://timsong-cpp.github.io/cppwp/n4950/dcl.attr.likelihood)
  permits repeated identical hints. Mixing likely and unlikely in one
  sequence is diagnosed in all modes. The hints do not change code layout.
* The original library sweep failed on the [move-only error](../tests/conformance/cases/library/expected-void-move.cpp).
  With the project's [C++23 wording](https://timsong-cpp.github.io/cppwp/n4950/expected.void.obs),
  copies of the exception share the moved error using dynamic storage.
  Copyable errors retain value semantics. The C++26 mode enforces the
  explicit copyability requirement from [LWG 3940](https://cplusplus.github.io/LWG/issue3940).

Across the 26 new attribute fixtures, Clang 24 and cfcpp agreed on
acceptance or rejection for 59 of 64 edition cases. Clang accepted
the nested fallthrough in all three modes and repeated likelihood and
[fallthrough](https://timsong-cpp.github.io/cppwp/n4861/dcl.attr.fallthrough)
attributes in C++20. The tests retain the selected drafts' rules.

## Focused follow-up checks

Rechecking five small programs at `24a6bc10` resolved the two
[using-directive](https://timsong-cpp.github.io/cppwp/n4950/basic.lookup.unqual)
examples. The frontend now diagnoses [ambiguity](https://timsong-cpp.github.io/cppwp/n4950/basic.lookup.general)
between distinct variables or types while preserving overload sets and
repeated paths to one declaration. The [frontend regression](../tests/frontend.py)
`test_namespace_lookup_identity` exercises both unqualified names and
namespace qualification.

### Dependent calls

For [unqualified dependent calls](https://timsong-cpp.github.io/cppwp/n4950/temp.dep.candidate),
ordinary namespace function lookup now uses the template definition
point. The frontend diagnoses [the original integer example](../tests/conformance/cases/templates/lookup-late-scalar.cpp)
with `E.lookup.name` because an integer has no associated namespace.
A later function in the namespace of an argument can still participate
through [ADL](https://timsong-cpp.github.io/cppwp/n4950/basic.lookup.argdep).
The [import test](../tests/conformance/cases/modules/lookup-import.cpp)
exercises both paths in the same template.

For [qualified calls](../tests/conformance/cases/templates/lookup-qualified.cpp),
`N::pick` uses the overloads visible in namespace `N` at definition.
`T::pick` can find members of the substituted class. The namespace
limit also applies to [function addresses](../tests/conformance/cases/templates/lookup-qualified-address.cpp)
and [using-directives](../tests/conformance/cases/templates/lookup-qualified-using.cpp).
There are early checks for a few non-dependent uses in an unused
definition, including a [returned name](../tests/conformance/cases/diagnostics/lookup-unused-object.cpp)
and a [call with fixed arguments](../tests/conformance/cases/diagnostics/lookup-unused-call.cpp).
In other expressions validation can still be deferred until instantiation.
A concrete function parameter also retains its non-dependent status
after substitution. The [lookup log](protocol.md) separates names excluded
by declaration order from candidates that participated in overload resolution.

The library declares the index overloads of `std::get` before the
templates that use them. The constrained `ranges::subrange` supplies
its accessors through a specialization, so [apply](../tests/conformance/cases/library/tuple-apply-subrange.cpp)
also works when `<tuple>` precedes `<ranges>`. The variant accessors
see `variant_position` before they form a qualified template-id.

~~~sh
python3 tests/conformance/run.py --bin build/bin --targets vm,host \
  --levels 0 --strict --filter '^(templates|modules)/lookup-|^library/tuple-apply-subrange'
~~~

### Declaration attributes

The two diagnostic disagreements found in the earlier comparison with
Clang 24.0.0git (`19e4816d`, arm64 Darwin) are now regression tests.
The [global variable](../tests/conformance/cases/diagnostics/no-unique-global.cpp)
violates [no_unique_address placement](https://timsong-cpp.github.io/cppwp/n4950/dcl.attr.nouniqueaddr).
A [later definition](../tests/conformance/cases/diagnostics/noreturn-late.cpp)
cannot introduce [noreturn](https://timsong-cpp.github.io/cppwp/n4950/dcl.attr.noreturn)
after a declaration without that attribute.

The frontend retains a field's potentially-overlapping status for
[common initial sequences](../tests/conformance/cases/library/no-unique-layout.cpp),
including [reflected fields](../tests/conformance/cases/library/reflect-aggregate-no-unique.cpp).
It can still give each such field its own storage. The check follows
the selected draft, including [N5050](https://timsong-cpp.github.io/cppwp/n5050/class.mem.general#27).
The VM diagnoses normal return from a `[[noreturn]]` function after
cleanup. The [constant evaluation case](../tests/conformance/cases/language/noreturn-constant.cpp)
records the change in [C++26](https://timsong-cpp.github.io/cppwp/n5050/dcl.attr.noreturn).
This check does not compare attributes across independently compiled units.

~~~sh
python3 tests/conformance/run.py --bin build/bin --targets vm,host \
  --levels 0,2 --strict --filter 'no-unique-|noreturn-'
~~~
