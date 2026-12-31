# C++ semantics roadmap

Prioritize the behavior of C++ programs in the three supported editions.
Keep the [engine and provider milestones](engine.md#roadmap-checkpoint)
as integration checks. The next unit of work is a specific language or
library requirement with a reproducible example.

## P0 · Establish the evidence

* [x] Index C++20, C++23 and C++26 expectations and observations by
  case, clause and reviewed requirement. The [inventory](../tests/conformance/README.md#standards-inventory)
  distinguishes positive, negative, boundary and edition-specific
  evidence. Keep growing the [reviewed subset](../tests/conformance/requirements.toml).
* [x] Move cv, reference, array and pointer transformations to library
  templates. The [builtin audit](builtins.md) enforces the reviewed
  boundary. Keep layout, lifetime and temporary-binding queries visible.
* [x] Add [line and branch coverage](audit.md#measure-compiler-source-coverage)
  per suite, plus [comparison profiles](audit.md#compare-implementations)
  for GCC, Clang and [EDG](edg.md). Record unavailable modes and libraries.
* [x] Pin selected Clang SemaCXX, GCC testsuite and libc++ inputs and
  try small [library consumers](audit.md#run-external-tests-and-consumers)
  for fmt, Catch2, range-v3 and nlohmann/json. Keep compatibility
  adaptations separately identified. The optional Catch2 implementation
  check runs a registered assertion in the VM and verifies its output.
* [x] Add [self-compilation](audit.md#rebuild-the-compiler) by translation
  unit, native stage linking, VM and native smoke tests and repeated
  rebuilds with object and executable comparisons. The native harness
  supports x86-64 Linux, arm64 macOS with a local SDK and
  [both Windows x64 profiles](windows.md#bootstrap-audit) with MSVC and
  the Windows SDK. Record translation, stage linking, execution and
  byte-for-byte reproducibility separately.
* [x] Verify three successive compiler builds on each Windows x64 ABI,
  [including binary comparisons](windows.md#three-successive-windows-builds).
* [x] Use a self-built driver for the two archives and modern
  [Google Benchmark](windows.md#google-benchmark) executables.
  Record the separate C++98 failure and the SDK and linker dependencies.
* [ ] Rebuild a complete external project with a self-built driver
  across every requested target and test in a supported configuration.
* [x] Require explicit Windows x64 ABI names and recover the original
  target when reading older IR, module interfaces and definition indexes.
  Check the [CL driver](windows.md#driver-options) with mixed objects and
  the CMake client with transitive header changes.
* [x] Check [forced includes](windows.md#driver-options) with both driver
  syntaxes, dependency scans and a Windows SDK header. Exercise the
  x86-64 CPUID interface against cl in both object directions.
* [x] Build the upstream LLVM minimal TableGen tool for the Microsoft
  ABI and compare all 32 generated headers against cl. Keep the five
  C translation units and their compiler explicit.
* [x] Build the full TableGen executable, compare the
  [tool option tables](windows.md#checking-generated-llvm-headers) and
  execute llvm-cxxfilt. Keep target generator differences visible.
* [x] Repeat the [X86 llvm-mc link](windows.md#assembling-and-inspecting-llvm-outputs)
  with one cfcpp snapshot and verify generated COFF with both callers.
* [x] Exercise LLVM Core and BitReader with the upstream llvm-dis client.
  Compare the complete output streams for valid and rejected inputs.
* [x] Compare symbolization, disassembly and bitcode writing in development
  builds. Track the [raw diagnostic differences](windows.md#assembling-and-inspecting-llvm-outputs).
* [x] Repeat the object and resource tool comparisons from one frozen
  compiler. The [nine-tool run](windows.md#assembling-and-inspecting-llvm-outputs)
  includes all 165 object and resource comparisons.
* [x] Repeat symbol, disassembly, IR and profile checks from the same
  [17-tool build](windows.md#assembling-and-inspecting-llvm-outputs). Record
  variable diagnostics and keep the C and MASM inputs separate.
* [x] Run [LLVM's own CMake build](windows.md#configuring-llvm-with-cmake-and-ninja)
  with cl as the C compiler and cfcpp as the C++ compiler. Compare both
  TableGen executables and both name tools against a separate cl build.
* [x] Check FileCheck, bitcode, COFF, IR and profile tools from the
  [19-tool CMake build](windows.md#configuring-llvm-with-cmake-and-ninja)
  against the same LLVM checkout built with cl.
* [x] Compile the [six LLVM translation units](windows.md#nested-class-lookup-in-llvm)
  that exposed namespace, friend and virtual destructor lookup failures.
  Keep object generation and execution of the LLVM clients separate.
* [x] Recompile the 20 failed objects from the larger LLVM build with
  the original CMake commands, including the vectorizer and Attributor.
* [x] Recompile [all 25 failing LLVM sources](windows.md#replaying-25-cmake-failures)
  from the subsequent 27-tool build with one driver. Verify the original
  inputs and AMD64 COFF outputs.
* [x] Link and compare [five more LLVM clients](windows.md#llvm-linking-and-archives)
  in an incremental build. Test IR linking, extraction, archives and
  object copying with cl and cfcpp callers.
* [x] Transfer standalone source tokens into the parser. Compare
  [LLVM object identity and peak memory](windows.md#one-shot-compilation-of-llvm-passbuilder)
  and check that provider imports still work without their sources.
* [x] Exercise the [incremental X86 build](windows.md#llvm-linking-and-archives)
  through the optimizer, code generator and JIT. Run generated objects
  and archives with cl and cfcpp clients.
* [x] Build and compare [eight upstream unit test groups](windows.md#comparing-upstream-llvm-unit-tests)
  with cl and cfcpp. Track skipped and disabled tests by name.
* [ ] Run the upstream ADT and Support executables with matching test
  inventories and outcomes on Windows x64.
* [ ] Rebuild and compare all 27 LLVM clients in a clean tree using
  one fixed cfcpp executable and one copy of its library headers.
* [ ] Support the DIA configuration and its structured exception handling
  dependencies. Verify the additional Windows debug information path.
* [x] Build and run [installed Microsoft header clients](windows.md#driver-options)
  for `<cstddef>`, `<type_traits>`, `<concepts>`, `<utility>`, `<compare>` and
  `<tuple>` with cl and cfcpp. Exchange vectorcall arguments, homogeneous
  aggregates and long decorated names with real cl objects.
* [x] Preserve [intrinsic vector layouts and calling conventions](windows.md#microsoft-intrinsic-vectors).
  Check 128- and 256-bit execution and inspect 512-bit code generation.
* [x] Exercise [installed Microsoft containers and strings](windows.md#driver-options)
  with cl and cfcpp, including shared ownership, atomics and string views.
* [x] Exercise [installed x64 variadic macros and small records](windows.md#x64-records-and-variadic-calls)
  with the Microsoft CRT and mixed MinGW C++ objects. Check register,
  stack and indirect results with both optimization levels.
* [ ] Extend cross-compiler class calls to more inheritance layouts and
  destructor ownership cases. Keep ABI-specific tests for each target.
* [ ] Run the 512-bit paths on a capable host, extend intrinsic operations
  and verify more of the installed standard library across object boundaries.
* [x] Build and relink a [static CMake library](windows.md#building-a-cmake-project)
  and its executable with Windows response files. Verify selective rebuilds.
* [x] Detect the C++ driver and link cl C objects into a CMake C++ target.
  Verify selective rebuilds for both Windows ABIs and all three editions.
* [x] Check [COFF section selection](windows.md#building-a-cmake-project),
  associated unwind data, live relocations and duplicate definitions.
* [x] Build the modern [Google Benchmark](windows.md#google-benchmark)
  executables under both Windows ABIs. Retain the unsupported C++98
  target and its failed build and test results.
* [x] Execute x86-64 timestamps and fixed-register outputs with supported
  [CPU instructions](windows.md#querying-x86-64-cpu-features).
* [ ] Repeat [class parameter cleanup](windows.md#class-parameters-and-crt-ownership)
  checks alongside a complete build of the LLVM consumers.
* [x] Scan [CMake module file sets](modules.md#named-modules-with-cmake-and-ninja)
  with Ninja response files. Verify that interface edits rebuild their
  consumers and leave unrelated units alone.
* [x] Compile the [compiler's own 25 module interfaces](windows.md#building-cfcpp-with-its-own-cmake-toolchain)
  and seven test consumers with cfcpp. Keep declaration points in the
  original header when re-exporting the same alias or overload.
* [x] Link and execute all seven consumers in one Windows CMake
  [self-build](windows.md#building-cfcpp-with-its-own-cmake-toolchain).
* [ ] Meet the ordinary provider test's time limit with the self-built
  compiler and test projects combining generated sources and named modules.
* [x] Measure [native inlining and x64 register allocation](status.md#native-calls-and-x64-registers)
  on compiler sources. Check direct and indirect calls, volatile memory
  effects, COFF grouping and unwind records with and without stack slots.
* [x] Compare CPU time, executable size and output on the same
  [self-built driver workloads](windows.md#timing-the-self-built-compiler).
* [x] Forward private scalar stores across dominated blocks, fold
  immediate operands and check x64 frame sizes against COFF unwind
  records. Compare [text section sizes](status.md#native-calls-and-x64-registers)
  on the same sources with unchanged compiler options.
* [x] Retest the same source and requests after the x64 instruction
  selection changes. Report [process CPU and output identity](windows.md#timing-the-self-built-compiler)
  separately from the original CTest time limits.
* [x] Fold signed x64 field offsets, store representable immediates and
  keep short-lived scalar inputs in registers. Verify the calling
  convention, memory operands and [unwind metadata](../tests/backend.py).
* [x] Inline small forward branches and allocate nonvolatile x64
  registers. Check [caller recovery](windows.md#preserving-registers-across-x64-calls)
  at partial prologues, body and epilogue on Windows.
* [x] Share immutable source paths across tokens and syntax nodes.
  Compare [LLVM PassBuilder](windows.md#one-shot-compilation-of-llvm-passbuilder)
  memory use and verify the full AMD64 object after each change.
* [x] Allocate parser scope tables on demand and verify that edits to
  a binding cannot change an earlier copy of the environment.
* [x] Follow [direct constant evaluation dependencies](windows.md#reducing-constant-evaluation-work)
  in the emitted IR. Retain the full linkage path for global addresses,
  indirect calls, deferred bodies and reflection.
* [ ] Measure repeated compilation of the standard and project modules
  and reduce the remaining gap with the host compiler.
* [x] [Link evidence](audit.md#combine-measurements) by edition to the
  same reviewed claim. Preserve reference diagnostic locations and
  separate the original and adapted external results.
* [x] Distinguish [per-edition reviews](standards.md#deciding-when-to-claim-support)
  from counts of passing programs. Exercise interleaved aliases and
  constants in independent module consumers and retain unevaluated
  parameter references in defaults.
* [x] Instantiate variable template-ids and functional conversions from
  [declaration-only interfaces](standards.md#independent-windows-module-consumers).
  Exercise defaults, packs, specialization selection and initialization
  after removing the module sources on both Windows ABIs.
* [ ] Review remaining language and library requirements by edition.
  Record diagnostics, object lifetime and exception guarantees as well
  as successful calls. Keep provisional draft features identifiable.
* [x] Exercise [friend function templates and C library callbacks](standards.md#friend-templates-and-c-callbacks-on-windows)
  on the VM and both x64 Windows profiles. Include throwing callbacks,
  active union members and the changed C++26 search result type.
* [x] Resolve [qualified friend templates](status.md#class-lookup-and-friend-declarations)
  by namespace or class, overload, signature and accessibility.
* [ ] Check friend declarations that name members of dependent class
  specializations and grant access across independently compiled modules.
* [x] Check [elaborated types](standards.md#elaborated-type-specifiers-on-windows)
  in local classes, template declarations and inherited members. Keep
  type aliases distinct from using-declarations.
* [x] Exercise [Windows CRT descriptors](windows.md#windows-declarations)
  in both x64 ABIs, including wide paths, sharing and large offsets.
* [x] Compile, archive and run [LLVMDemangle](windows.md#building-llvmdemangle)
  on both Windows x64 targets across all three editions. Compare API
  results against MSVC and upstream expected strings separately.
* [x] [Compile project sources and run four LLVM Support units](windows.md#building-llvm-support)
  with independent checks for UTF conversions and MSVC comparisons for
  invalid input, short buffers and unaligned data.
* [x] Link a [closed LLVM Support program](windows.md#linking-a-closed-llvm-program)
  from independent IR files. Compare APInt arithmetic, StringRef searches
  and JSON UTF handling with an executable linked to the full cl archive.
* [x] Run the [LLVM container client](../tests/llvm-containers.cpp)
  with both Windows ABIs, all three editions and two optimization levels.
* [x] Run the [LLVM JSON parser](../tests/llvm-json.cpp) with Windows
  paths, error reporting and signal handling in separate translation units.
  Check successful parsing, embedded zero bytes, nested arrays and errors.
  All twelve configurations matched the cl reference. See the
  [JSON parser results](windows.md#linking-a-closed-llvm-program).
* [x] Support [Windows UUIDs](windows.md#windows-type-identifiers) for
  records and enumerations, including independent module import and
  mixed compiler references to the same GUID.
* [x] [Link and execute four clients](windows.md#complete-support-and-demangle-archives)
  and the original `llvm-undname` against complete LLVMSupport and
  LLVMDemangle archives. Compile the C inputs separately as C.
* [x] Build the upstream FileCheck utility and library with cfcpp and
  run the Microsoft name tests using both tools from the same build.
  Verify failures with stderr redirected in its original order.
* [x] Check [out-of-line member classes and deferred definitions](status.md#class-template-completion-and-assignment)
  before the private fragment, at translation unit completion and in
  contexts that need a result immediately.
* [x] Resolve inherited implicit assignment operators through named
  calls, member pointers and declaration images. Verify both entries
  in a Microsoft x64 client's import table.
* [x] Check [constructor selection and separate definitions](status.md#constructors-and-separate-definitions)
  with inherited overloads, template default arguments, implicit
  exception specifications and explicit instantiations.
* [ ] Extend member lookup comparisons to conflicting injected names
  in dependent bases and nested qualifiers involving conversions.
* [x] Carry system and fallback includes through the command line,
  request protocol and header unit build. Check the [Windows extensions](windows.md#system-headers-and-layout)
  against MSVC objects and executable clients.
* [x] Compile all platform-dependent Support C++ units with the installed
  SDK. Keep the explicit GNU atomic implementation selection visible.
  Check language linkage with SDK and bundled headers in both orders.
* [ ] Repeat the complete archive and executable checks using a self-built
  compiler, then test option parsing and TableGen with generated headers.
* [ ] Reduce remaining external discrepancies into reviewed requirements.
  Increase the share of consumers executed with unmodified headers.
  Run a stable self-hosted compiler through the complete clause suite.
* [x] Exercise scalar and vector deleting destructors across Microsoft
  x64 objects and DLLs, including a secondary receiver, over-aligned
  arrays and a separately defined deallocation function. Keep [layout
  boundaries](layout.md#non-virtual-bases-on-microsoft-x64) explicit.
* [x] Check [virtual base tables](layout.md#virtual-base-class) in
  both directions across Windows x64 objects and DLLs for nonempty,
  non-polymorphic shared bases. Compare strides, shared addresses,
  mutations through either arm and calls using a separate vfptr.
* [x] Exercise [Microsoft x64 dispatch](windows.md) through empty
  and polymorphic virtual bases. Check secondary vfptrs, covariant
  returns and the active constructor in a shared diamond.
* [x] Check [Microsoft virtual-base RTTI](windows.md) through shared
  and repeated subobjects, including callbacks during construction
  and destruction with signed displacements.
* [x] Check [deletion through virtual bases](windows.md) in both
  compiler directions. Include an earlier shared receiver, class
  and global array release, nested elements and an empty allocation.
* [x] Preserve implicit global allocation and deallocation in both
  directions across module imports. Exercise [freestanding deletion](../tests/conformance/cases/modules/implicit-storage-secondary.cpp)
  with a private allocation header and check placement lookup separately.
* [x] Exchange [constructors](../tests/abi/msvc_virtual_ctor.cpp)
  and [destructors](../tests/abi/msvc_virtual_dtor.cpp) of classes with
  non-polymorphic virtual bases across Microsoft x64 objects and DLLs.
  Verify a separately compiled virtual base cleanup handler in both link
  orders and in a static library.
* [ ] Extend special member interchange to construction vfptrs in
  polymorphic virtual bases. Check exception unwinding between runtimes
  separately from register and stack restoration.

* [x] Check [external data linkage](../tests/abi/msvc_linkage.cpp)
  and [selectany COMDATs](../tests/abi/msvc_selectany.cpp) in both MSVC
  object orders, with each compiler supplying the definitions.
* [ ] Test initialization and destruction of dynamically initialized
  selectany objects across a static archive and a DLL.

## P0 · Improve frontend analysis

* [x] Extend [temporary lifetimes](status.md#constant-objects-and-reference-lifetimes)
  through selected static and thread-local bindings, nested aggregates
  and repeated default member initializers. Test construction failure
  and the zero-byte base case from Microsoft's string implementation.
* [x] Check parenthesized aggregate arguments, nested reference members
  and list backing arrays in local cleanup and constant evaluation.
* [ ] Track object replacement through reference bindings. Resolve
  [remaining lifetime differences](standards.md#template-ordering-and-expression-lifetimes-on-windows)
  for default member initializers and arrays.
* [x] Match dependent constant parameter packs, expand enclosing packs
  in member parameter types and check the conversions on application.
  Exercise these paths with [integer sequences](status.md#template-bodies-and-deduction).
* [x] Merge namespace and static member variable templates, retain pending
  uses, and link [explicit definitions across objects](windows.md#variable-templates-across-objects).
  Check identity and dynamic initialization with independently compiled clients.
* [x] Match [member variable template patterns](status.md#template-bodies-and-deduction)
  under nested template heads. Resolve partial specializations in the
  primary template's namespace through using directives.
* [ ] Extend these checks to exported templates with private declarations,
  module partitions and mixed-toolchain TLS initializers.
* [x] Match fixed integral and adjusted parameter types when binding
  template template arguments. Check conversions when applying them.
* [x] Deduce a template name independently of its arguments, including
  both components of a [pointer to member](status.md#template-bodies-and-deduction).
  Compare overloads and class and variable template specializations.
* [x] Validate empty conversions to void in discarded expressions,
  constant evaluation and expanded parameter packs.
* [x] Use chained primary defaults in [partial ordering](status.md#template-bodies-and-deduction)
  and reject identity specializations without a stronger constraint.
* [x] Resolve fixed operands of function template patterns in declaration
  scope. Compare aliases for arrays, member pointers and functions and
  preserve the type of converted constant arguments.
* [x] Use an explicitly supplied primary or alias when deducing nested
  arguments, including selection among different base templates.
* [x] Distinguish a typed braced expression from a braced sublist when
  apportioning initializer clauses to aggregate members.
* [x] Consume complete labelled statements in discarded constexpr
  branches and retain fixed local types in member-template lookup.
* [ ] Complete ordering of member overloads where a pack size initializes
  a constant argument of dependent type. Recheck the LLVM Support tests.
* [x] Check [grouped declarations and block lookup](status.md#grouped-declarations-and-block-lookup)
  against adjustments of parameter types, tag hiding and alias conflicts.
* [x] Check [dependent type names](status.md#dependent-type-names-and-local-declarations)
  in casts, declarations and requirements across the C++23 grammar change.
  Preserve local template bindings through prefixed attributes.
* [x] Check [fixed local arguments](status.md#scope-and-type-dependence-in-template-definitions)
  at template definition time, including shadowing, control statements
  and mixed dependent operands.
* [ ] Extend these checks to general expressions and lookup in class
  templates with dependent bases.
* [ ] Reconcile remaining constrained packs, nested defaults, and
  redeclarations before and after exporting a specialization. Investigate
  [reference compiler differences](standards.md#constant-objects-lifetime-and-template-arguments).
* [x] Check [constant destruction and lifetime extension](status.md#constant-objects-and-reference-lifetimes)
  on the complete object and distinguish an address from a read.
* [x] Handle runtime conditionals with distinct subobject paths,
  including initialization failure and reverse destruction order.
  Compare [nested lifetime checks](standards.md#reference-lifetimes-on-windows)
  across the two Windows ABIs and the checked VM.
* [x] Select the active library's comparison category constants and
  evaluate immediate conversions in defaulted comparison bodies.
* [x] Share range-for binding across parsing and module replay. Track
  dependent endpoint calls and active objects across jumps. Check
  [reference downcasts and operator specialization](status.md#range-access-specialization-and-lifetime).
* [ ] Compare discarded statement diagnostics, lifetime changes on jumps
  over arrays and the interaction of late specializations with virtual
  dispatch and constant evaluation in each edition.
* [x] Rank [braced copy sources](status.md#braced-parameters-and-auto-lists)
  alongside direct constructor calls. Deduce auto lists and range-for
  element types before resolving untyped clauses.
* [x] Check [overloaded arguments and class scope](status.md#overloaded-arguments-and-class-scope)
  in converting constructors, callback deduction, friend templates,
  unevaluated field references and delayed default arguments.
* [x] Rank [surrogate calls](status.md#calling-class-objects-through-conversions)
  alongside call operators. Check access, object adjustment, conversion
  ordering and copy-list-initialization through function pointers.
* [x] Check qualified unscoped enumerators through class objects and
  distinguish unrelated enums, including the C++26 arithmetic boundary.
* [x] Carry [local declaration types and character literals](status.md#template-bindings-across-module-boundaries)
  through semantic interfaces. Respect ordinary class hiding, earlier
  declarations, fixed base members and type access before substitution.
* [x] Import [braced call arguments](status.md#template-bindings-across-module-boundaries)
  through semantic interfaces. Test nested lists, designators, packs,
  surrogate calls, requirements and invalid conversions.
* [x] Check [default argument conversions](status.md#discarded-values-and-default-arguments)
  at the declaration and defer selected runtime body requests until use.
* [x] Share reachable default arguments and definitions across
  [interface partitions](modules.md) and their primary. Compile importers
  from the final semantic image and link separate provider objects.
* [x] Test calls through inherited pointer conversions and defaults
  bound to objects, overloaded functions, arrays, strings and aggregate
  temporaries with separately compiled partitions.
* [x] Preserve exported using-declarations naming interface partition
  overloads, types, objects, templates and enumerators in semantic-only
  output. Verify declaration order and individual overload identities
  after removing the intermediate images.
* [x] Parse record and enum definitions in ordinary aliases and reject
  definitions in alias templates. Keep actual anonymous union objects
  distinct from unnamed types in member aliases.
* [ ] Check cross-unit naming of unnamed records and enumerations in
  typedefs and aliases, including module images and ABI spelling.
* [x] Rank built-in unary, increment, decrement and short-circuit
  operators against user-defined overloads. Check access to the selected
  conversion and preserve the operand value category.
* [x] Look up base names in the class under definition and check written
  qualifiers before resolving injected class names. Track captures in
  default member initializers and local classes.
* [x] Resolve dependent enumerators during substitution and separate
  deduction from conversion for function pointer parameters.
* [x] Use prefix increments in copy, fill, generate, transform and
  reverse-copy loops. Check [single-pass input](../tests/conformance/cases/library/algorithm-cursor-stream.cpp)
  and [failed assignments](../tests/conformance/cases/library/algorithm-cursor-exception.cpp).
* [x] Preserve each translation unit's [implicit function requests](status.md#template-bodies-and-deduction)
  across recursive imports. Exercise the private fragment boundary,
  declaration-only consumers and semantic trace ancestry.
* [x] Check non-deduced template-ids, explicit prefixes across base
  specializations and selected base adjustments in construction and
  assignment traits. Retain negative checks on mixed deduction contexts.
* [x] Check fixed calls in complete class templates, preserve bound
  templates through imports and distinguish dependent declarations
  from expressions after alignment specifiers and attributes. Compare
  [diagnostics in all three language modes](standards.md#class-template-lookup-and-dependent-declarations-on-windows).
* [ ] Compare the treatment of constexpr specializations at runtime
  and binding changes at multiple instantiation points. Extend these
  checks to imported constrained members and class specializations.
* [ ] Extend the [focused tests](standards.md#lookup-conversions-and-thread-ownership-on-windows)
  to compound constraints on overload sets across separately compiled
  partitions, including default arguments declared in another unit.

* [x] Preserve [function types in typedefs](status.md#function-declarations)
  through parameter adjustment, pointer and reference formation, member
  qualifiers, redeclarations and overload selection.
* [x] Resolve parameter types, trailing return types and initializers in
  the target namespace of a qualified declarator. Check prior declarations
  in the namespace and its inline namespaces.
* [x] Resolve qualified friend constructors, destructors and conversions.
  Preserve global qualification and skip class scopes in ordinary
  non-member operator lookup.
* [x] Check fixed void aliases before template deduction and distinguish
  member aliases whose types depend on the enclosing template.
* [x] Require a selected function body for evaluated reference binding
  and check access to static member functions.
* [x] Reconcile C entities found in different scopes and check the
  provenance of default arguments after overload selection.
* [ ] Resolve incomplete versus completed C array types across scopes
  and test which declarations are visible during constant evaluation.

1. [Namespace search and declaration order](SEMANTIC-ARCHITECTURE.md#start-with-a-name-use)
   now cover ordinary uses, overload sets, introductions and late
   declarations. ADL tracks base classes separately from argument types.
   Out-of-class definitions bind renamed parameters by position.
   Template arguments carry translation-unit identity
   into object emission. Continue moving parser table reads behind
   shared queries. Definition-time non-dependent checks now cover
   multi-statement function templates, simple locals, qualified
   namespace names and calls with strictly non-dependent arguments.
   [Mixed fixed parameters and literals](../tests/conformance/cases/templates/lookup-literal-adl.cpp)
   retain the definition-time ADL candidates, including built-in
   arithmetic on fixed operands. [Nested template arguments](../tests/conformance/cases/templates/lookup-parameter-mixed.cpp)
   preserve dependence even if the fixed and dependent specializations
   coincide after substitution. Casts, queries and expanded
   function arguments retain type dependence across folding.
   [Grouped comparisons](../tests/conformance/cases/templates/pack-group-nested.cpp)
   and [shifts](../tests/conformance/cases/templates/pack-group-init.cpp)
   inside a pack expansion preserve the surrounding argument boundaries.
   [Qualified operator calls](../tests/conformance/cases/templates/qualified-operator-copy.cpp)
   retain their full operator-id after a class template-id. Separate
   [qualified friend specializations](status.md#class-lookup-and-friend-declarations)
   from friendship granted to a primary template. Extend these checks
   to dependent qualifiers imported from other modules.
   Conversion ranking covers [nearer bases and member pointers](../tests/conformance/cases/initialization/overload-nearer-base.cpp),
   [competing constructors and conversion functions](status.md#class-and-reference-initialization)
   and [heterogeneous lists with several worst conversions](SEMANTIC-ARCHITECTURE.md#compare-lists-with-several-worst-conversions).
   [Conversion templates](../tests/conformance/cases/templates/conversion-template-subsumption.cpp)
   compare result patterns and corresponding constraints. A specialization
   must leave an [exact match](../tests/conformance/cases/initialization/conversion-template-result.cpp)
   even with a fixed return type. [Result deduction](SEMANTIC-ARCHITECTURE.md#deduce-a-conversion-function-result)
   handles aliased array and function references, pointers to members
   and dependent exception specifications. Track CWG 2492 and extend
   declarator composition to additional nested pointer layers.
2. [Dependent type substitution](SEMANTIC-ARCHITECTURE.md#substitute-a-dependent-type)
   covers nested aliases, class template-ids, type defaults and
   [integer expressions](../src/front/dependent_value.cpp) in mixed
   applications, defaults and
   [array bounds](../tests/conformance/cases/templates/alias-array-grid.cpp).
   [Class templates](../src/front/dependent_members.cpp) use
   the same nodes to form their field types upon completion.
   [Member template deduction](../tests/conformance/cases/modules/semantic-member-pair-prefix.cpp)
   expands a fixed class prefix before matching the corresponding types
   or values in a joint expansion. Semantic import preserves the
   argument boundaries in [nested lists of pairs](../tests/conformance/cases/modules/semantic-member-pair-list.cpp)
   and [nested and outer expansions](../tests/conformance/cases/modules/semantic-nested-args-doubled.cpp).
   Extend these patterns to compound defaults and grouped function
   pointer declarators that still need source replay.
   Reflection shares the binder for types, values, templates and
   constraints on primary class, alias, variable and function templates,
   including members, and on concepts. A [saved function template](reflection.md#reflect-a-function-specialization)
   remains distinct from overloads added later.
   An ordinary [inline call](../tests/conformance/cases/modules/semantic-selected-constraint.cpp)
   retains its provider-selected overload and concrete template arguments
   after source removal. This includes supported default arguments, field
   initializers and [constexpr constructor initializers](../tests/conformance/cases/modules/semantic-selected-ctor-nested.cpp).
   A reverse index now links a forward declaration to pending class
   and function instantiations. A declaration-only module can preserve an
   [incomplete primary](../tests/conformance/cases/modules/semantic-forward-primary.cpp)
   or partial specialization, including defaults and the class-key.
   Extend dependency tracking to changes in
   lookup results before reusing instantiations across translations.
   Keep the original class pack in a [trailing constraint](../tests/conformance/cases/diagnostics/member-pack-order-pair.cpp)
   and its [member aliases](../tests/conformance/cases/templates/constraint-member-pack-empty.cpp)
   for partial ordering. Check the [current instantiation](../tests/conformance/cases/diagnostics/constraint-current-reversed.cpp)
   by argument position before selecting qualified aliases. Expand the
   bound pack for satisfaction. Keep the [declared type](../tests/conformance/cases/templates/constraint-measure-initializer-sum.cpp)
   of a constant parameter through unevaluated operands. Preserve the
   distinction between [static members and namespace objects](../tests/conformance/cases/diagnostics/module-static-mapping-hidden.cpp)
   when ordering imported declarations. Use the [bound type](../tests/conformance/cases/modules/semantic-projected-composed.cpp)
   for a size query in a chained default. Enter the call operator's template
   head after binding its [capture initializers](../tests/conformance/cases/modules/semantic-projected-capture.cpp).
   Check [fixed specializations](../src/front/template_lookup.cpp) at
   definition time. A [matching definition](../tests/conformance/cases/templates/definition-matching-constraint.cpp)
   can supply a member before the primary is complete. Track complete-class
   contexts through nested declarations and [default template arguments](../tests/conformance/cases/templates/definition-default-composed.cpp).
   Resolve [intervening member types](../tests/conformance/cases/templates/nested-injected-base-type.cpp)
   before an enclosing injected name. Track a [class template friend](../tests/conformance/cases/templates/unbound-friend-many-grantors.cpp)
   by its primary declaration before ordinary lookup can find it.
   Check [corresponding constraints](../tests/conformance/cases/diagnostics/iterator-friend-reversed.cpp)
   when the friend repeats the surrounding template head.
   Carry the [current instantiation](../tests/conformance/cases/modules/semantic-class-scope-alias-injected.cpp)
   through semantic module images. Evaluate a member's exception condition
   in the complete class, including [function parameter packs](../tests/conformance/cases/modules/semantic-class-scope-parameter-pack.cpp).
   Extend this to callbacks, dependent defaults and cycles between
   complete-class contexts.
   An [imported transfer declaration](../tests/conformance/cases/modules/semantic-transfer-constraint-move-inhibit-copy.cpp)
   can still suppress an implicit copy when its requirement is false.
   Extend the same separation of declaration, eligibility and selection
   to dependent virtual overrides and prospective destructors.
3. Exercise the [module boundary](modules.md) with generated declarations,
   partial specializations and re-exports. Validate the semantic index
   alongside the replay image. The [cross-unit checks](SEMANTIC-ARCHITECTURE.md#compare-definitions-across-source-units)
   cover supported template patterns, instantiated calls, used default
   arguments, class and alias template-ids, variable templates,
   concept-ids, nested defaults, implicit constructors and memberwise
   assignment. Inline functions and instantiated free function templates
   also compare contract predicate bindings across translation units.
   Class definitions include member predicates. Nested parameter
   defaults are checked for exposure of translation-unit-local types.
   The exposure and [contract capture checks](contracts.md) now share the
   declaration scopes of selections, loops and structured bindings.
   Resolve ambiguous type names and complex declarators in the parser.
   [Saved definition indexes](modules.md#compare-independently-compiled-definitions)
   apply the same checks to independent compilations. Exercise the
   [incremental builder](modules.md#incremental-native-build) with
   import-only images, including private fragment edits and external
   providers. [Standalone declarations](modules.md#declaration-only-interfaces)
   cover ordinary functions, namespace variables, scalar and aggregate
   constants, named object addresses, lvalue reference bindings, aliases,
   simple aggregates (including
   reflection-generated fields, anonymous union member initializers,
   defaulted assignment operators, friend defaulted `operator==`, and
   class-scope `using enum`), alias and class templates
   with type, multi-token fundamental, scalar (integral, `bool`, floating-point with exact
   IEEE-754 bits, enumerations and `nullptr_t`, plus arithmetic,
   comparison and logical defaults), placeholder `auto`, pointer (including `nullptr`
   defaults), lvalue-reference and structural aggregate class
   parameters, trailing parameter packs, `sizeof...(P)`, C++26 pack indexing
   (`Ts...[I]`, `Ns...[I]`), and deduced `constexpr auto` variable templates
   and static data members, constrained
   template parameters (`template <Concept T>` and `template <Concept auto N>`),
   template-template parameters (`template <template <...> class C>`),
   deduced `auto`/`decltype(auto)` return types, C++20 abbreviated function
   templates (including variadic packs and folds), `decltype(expr)` type patterns,
   `requires`-expressions in semantic concepts and templates, C++23 `auto(x)`/`auto{x}`
   decay-copy, C++26 `= delete("reason")` on class template members and free
   function templates, member function templates (including constrained,
   deduced, static, const, ref-qualified, and variadic forms), nested enums
   (scoped, unscoped, and anonymous), and nested structs/classes inside
   semantic class templates, dependent qualified
   member types (`typename T::member`, nested chains,
   `typename Template<T>::member`, and `typename Self::member`), simple
   `requires`-clauses, simple `DependentValue` concepts, `constexpr` and
   `inline constexpr` variable templates (including pointer/array types,
   braced aggregate/array initializers, and explicit specializations),
   conditional ternary expressions (`?:`), `static_cast`, single-token
   scalar/template-parameter functional casts, dependent `T::member`
   static constants and enumerators, concept-id expressions, module-local
   function template calls (deduced and with explicit template arguments)
   and overloaded free functions, member access (`.`),
   arrow (`->`), subscript (`[]`), postfix member calls, and unary
   `*`/`&` in `DependentValue`,
   simple return-expression, `if`/`if constexpr`/C++23 `if consteval` return, local
   `const`/`constexpr`, injected-class-name, reference, and pointer
   variable, mutating statement-sequence, compound
   assignment, increment/decrement, `while`/`for`/range-`for`/`do-while` loop (with
   `break`/`continue`), structured bindings (standalone and in range-`for`),
   `switch` (`case`/`default`), `sizeof`/`alignof`
   scalar and expression queries, reference-returning, bare-`this`, and
   `void`-returning `constexpr`,
   `consteval` and `inline` free and
   non-virtual member functions (including `const` and ref-qualified
   `&`/`&&` overloads, C++23 explicit object parameters, conditional
   `explicit(expr)` and `noexcept(expr)` specifiers, trailing return
   types, member trailing `requires`-clauses, `static`
   methods, unambiguous same-class and unqualified member calls,
   inherited fields and dependent `this->field`, cross-module semantic
   template calls/concepts/constants, explicit specialization
   methods, class-template member functions with deferred body
   instantiation, and free function templates
   with deduction, trailing `requires`-clauses, constraints, overloads,
   and aggregate returns),
   defaulted `operator==` and `operator<=>` (auto and explicit ordering
   categories, on both class templates and ordinary exported classes),
   `static_assert`, overloaded member (including compound
   assignment, inc/dec, `->`, `<=>`, and C++23 static `operator()`/`[]`)
   and conversion operators, parameter default arguments, injected-class-name
   self-references, dependent template-id base constructor initializers,
   partial class and variable template specializations, defaulted/deleted
   assignment operators and destructors (with `noexcept(expr)`,
   `requires`-clauses, multiple constrained destructors, and custom
   statement bodies),
   class-scope `using`-declarations in class templates, array-reference
   and array-pointer parameter/alias declarators, parameter pack fold
   expressions,
   and defaulted/deleted, delegating, or `constexpr` (empty- or
   statement-body) constructors in class templates, member access specifiers, `alignas`, bit-fields,
   `[[no_unique_address]]`, base classes (including dependent, multiple,
   private and virtual bases), nested type aliases, `static constexpr`
   data members, class-scope `using enum`, explicit class template
   specializations, constant, earlier-field, `this`-dependent, global-object
   and function-call scalar and non-scalar array/aggregate runtime
   default member initializers on ordinary aggregates and braced
   array/aggregate initializers on aggregate class templates, concrete
   class template
   specializations in exported signatures, aliases, records and objects
   (including named global object pointer/reference and structural
   aggregate class/union bindings, public non-virtual base classes,
   and non-aggregate structural classes with `constexpr` constructors
   and out-of-line member functions), inline namespaces, namespace
   aliases, namespace-scope `using`-declarations, `using enum`,
   module-local `using`-directives, function types and function pointers
   (including `noexcept`, variadic, fields, and `nullptr` constants),
   default function arguments on free functions and methods,
   scoped, unscoped and opaque fixed-base enumerations, dependent array
   bounds, aggregate deduction and re-exported dependencies.

   [List initialization across imports](../tests/conformance/cases/modules/semantic-template-lists.cpp)
   now covers nested and designated clauses, brace elision, union variants,
   constructor initializers, static data, typed locals, default arguments
   and returns. Multiple declarators retain independent pointer, bit-field
   and array declarations. Grouped `static constexpr auto` declarations
   preserve which members share a placeholder.
   [Template parameter defaults](../tests/conformance/cases/modules/semantic-template-defaults.cpp)
   can precede a trailing pack or a deduced function template parameter.
   [Member declarations](../src/front/dependent_members.cpp)
   retain their definition context until a use needs the body, default or
   exception specification. [Mixed placeholder declarations](../tests/conformance/cases/modules/semantic-template-placeholders.cpp)
   retain pointer layers, references and `decltype(auto)`.
   [Lambda initializers](../tests/conformance/cases/modules/semantic-template-lambdas.cpp)
   reconstruct captures, generic call operators and nested closures at
   instantiation. [Function templates](../tests/conformance/cases/modules/semantic-template-packs.cpp)
   can have non-final template and function parameter packs.
   [Compound expansions](../tests/conformance/cases/modules/semantic-template-expansions.cpp)
   bind nested template-ids, simultaneous packs, calls and folds.
   [Template template parameters](../tests/conformance/cases/modules/semantic-ttp.cpp)
   preserve a trailing type or integer pack, including empty applications,
   nested template-ids and multiple independent transformations such as
   `C<const Ts*..., Ts&...>` and `C<(Ns - 1)..., 0, (Ns + 1)...>`.
   Imported nested template template parameters now accept forwarded
   templates. The inner head binds its own type, integer and
   [template defaults](../tests/conformance/cases/modules/semantic-template-forwarding.cpp)
   before applying the argument. Defaults can refer to parameters from
   multiple enclosing lists. Named defaults preserve the provider's
   [class or alias template](../tests/conformance/cases/modules/semantic-template-binding.cpp)
   or [C++26 concept](../tests/conformance/cases/modules/semantic-concept-default.cpp).
   Imported [class and alias applications](../tests/conformance/cases/modules/semantic-template-application.cpp)
   accept explicit named and forwarded templates. A head constraint can use
   the outer bindings and the inner defaults together. Imported
   [concept arguments](../tests/conformance/cases/modules/semantic-concept-types.cpp)
   retain qualified member types, pointer and reference layers.
   [Nested class and alias arguments](../tests/conformance/cases/modules/semantic-concept-class-id.cpp)
   use the same type patterns as declarations. They can include
   [forwarded templates](../tests/conformance/cases/modules/semantic-concept-template-id.cpp)
   or [defaults from the parameter head](../tests/conformance/cases/modules/semantic-concept-class-head.cpp).
   [Type requirements](../tests/conformance/cases/modules/semantic-template-alias-requirement.cpp)
   and [size and alignment queries](../tests/conformance/cases/modules/semantic-template-query.cpp)
   bind their dependent type operands in the same declaration image.
   A [dependent member](../tests/conformance/cases/modules/semantic-qualified-shadow.cpp)
   retains the definition-time binding of its qualifier and performs
   member lookup after substitution. Ordinary free function templates
   retain their [definitions](../tests/conformance/cases/modules/semantic-ordinary-plain.cpp)
   across independent imports, including after a [provider-side instantiation](../tests/conformance/cases/modules/semantic-instantiated-overload.cpp).
   [Braced export declarations](../tests/conformance/cases/modules/semantic-export-scope-block.cpp)
   can contain explicit instantiations. Static members defined in an
   [exported namespace](../tests/conformance/cases/modules/semantic-export-scope-nested.cpp)
   retain their class binding. [Compiler differences](modules.md) remain.
   Dependent [destructor calls](../tests/conformance/cases/modules/semantic-dtor-qualified.cpp)
   preserve qualification, argument packs, and virtual dispatch.
   Imported templates retain [ordinary overload sets](../tests/conformance/cases/modules/semantic-lookup-definition.cpp)
   and [using-declaration positions](../tests/conformance/cases/modules/semantic-using-both.cpp).
   Exported using-declarations check [each overload](../tests/conformance/cases/diagnostics/module-using-mixed.cpp)
   and retain [global module attachment](../tests/conformance/cases/modules/semantic-link-external.cpp).
   [Corresponding declarations](../tests/conformance/cases/diagnostics/module-attach-import-fns.cpp)
   must agree on attachment even after a re-export. A distinct
   [template signature](../tests/conformance/cases/modules/attach-cross-fptr.cpp)
   can introduce an overload. The [global fragment tests](../tests/modules.py)
   check attachment against included declarations and keep private
   overloads out of the importer's lookup set.
   Global templates can be [completed in an importer](../tests/conformance/cases/modules/attach-global-pointer.cpp)
   with the identity of existing specializations preserved.
   Imported [function template declarations](../tests/conformance/cases/modules/semantic-fwd-overload.cpp)
   also support pending calls, [dependent defaults](../tests/conformance/cases/modules/semantic-fwd-dependent-default.cpp)
   and [exception conditions](../tests/conformance/cases/modules/semantic-fwd-condition.cpp)
   after removing the interface source.
   [Global module definitions](../tests/conformance/cases/modules/global-link-bridge.cpp)
   link to ordinary callers on both x64 Windows profiles, including
   [mixed MSVC objects](../tests/msvc.py) on the Microsoft ABI.
   [Named interfaces](../tests/conformance/cases/modules/native-link-defined.cpp),
   [re-exports](../tests/conformance/cases/modules/native-link-chained.cpp)
   and [partitions](../tests/conformance/cases/modules/native-link-partition.cpp)
   also link in both directions using each compiler's own module files.
   C++26 reflection queries follow [class and template linkage](../tests/conformance/cases/modules/units/semantic_link_query_pattern.cppm).
   Importers distinguish [using-declarators](../tests/conformance/cases/diagnostics/reflect-import-nested.cpp)
   from [type aliases](../tests/conformance/cases/modules/semantic-attachment-record.cpp)
   during reflection.
   Lookup merges [nominated overload sets](../tests/conformance/cases/modules/semantic-nominate-pointer.cpp)
   and [duplicate paths](../tests/conformance/cases/modules/semantic-nominate-diamond.cpp).
   An unqualified call can add [ADL candidates](../tests/conformance/cases/modules/semantic-lookup-explicit-type.cpp)
   even when [ordinary lookup was empty](../tests/conformance/cases/modules/semantic-adl-empty.cpp).
   Imported parameter types preserve
   [adjustment](../tests/conformance/cases/modules/semantic-parameter-array-alias.cpp)
   and [inherited defaults](../tests/conformance/cases/modules/semantic-parameter-default-type.cpp).
   [Explicit member template calls](../tests/conformance/cases/modules/semantic-memberid-ordered.cpp)
   now resolve against the substituted receiver. An
   [empty argument list](../tests/conformance/cases/modules/semantic-memberid-empty.cpp)
   still selects templates only after an
   [empty expansion](../tests/conformance/cases/modules/semantic-call-pack-empty.cpp).
   Imported calls can use [two packs in lockstep](../tests/conformance/cases/modules/semantic-call-pack-zip.cpp)
   and [nested expansions in a fold](../tests/conformance/cases/modules/semantic-call-pack-outer-mixed.cpp).
   Argument patterns preserve [dependent array bounds](../tests/conformance/cases/modules/semantic-form-pack-matrix.cpp)
   and the [value category of a decltype operand](../tests/conformance/cases/modules/semantic-form-pack-forwarding-lvalue.cpp).
   In source, [static member variable templates](../tests/conformance/cases/templates/disambiguate-member-variable-once.cpp)
   evaluate the discarded receiver once. Cover distinct destructor
   qualifiers and expansions in qualified base calls.
   [C++26 concept template parameters](../tests/conformance/cases/modules/semantic-concept-argument.cpp)
   retain their heads and positional uses in imported constraints and
   [dependent class template-ids](../tests/conformance/cases/modules/semantic-concept-application.cpp).
   [Concrete concept packs](../tests/conformance/cases/templates/constraint-concept-pack.cpp)
   participate in ordering from source and
   [declaration-only interfaces](../tests/conformance/cases/modules/semantic-concept-pack.cpp).
   Forwarding a pack in a [concept-id](../tests/conformance/cases/modules/semantic-apply-nested.cpp)
   or [compound requirement](../tests/conformance/cases/modules/semantic-apply-result-local.cpp)
   preserves the inner expansion separately from an enclosing fold.
   [Alias mappings](../tests/conformance/cases/modules/semantic-alias-mapping.cpp)
   support composition and defaults in overload ordering. Compare
   [expanded constants](../tests/conformance/cases/modules/semantic-order-pack-sizes.cpp)
   after conversion to the parameter type. A [deduced constant](../tests/conformance/cases/diagnostics/constraint-fixed-auto.cpp)
   retains its type. Member ordering now distinguishes [enclosing and
   inner parameters](../tests/conformance/cases/diagnostics/constraint-outer-depth.cpp)
   and keeps a [forwarded enclosing concept](../tests/conformance/cases/diagnostics/module-enclosing-forward.cpp)
   dependent. A [member alias](../tests/conformance/cases/modules/semantic-member-map-pointer-chain.cpp)
   in a declaration image preserves its original parameter positions,
   qualifiers and declarator layers. Extend this to function types,
   nested folds and further class partial specializations.
   Continue with declarations outside the
   [supported grammar](modules.md#declaration-only-interfaces).
4. The [reflection](reflection.md) evaluation context keeps staged
   aggregate definitions incomplete during layout, member, designator,
   trait, [substitution](../tests/conformance/cases/library/reflect-staged-substitution.cpp)
   and nested `define_aggregate` queries. Failed probes leave the
   pending definition untouched. A successful block can publish an
   [explicit specialization through a re-export](../tests/conformance/cases/modules/reflect-injected-specialization.cpp).
   Generated arrays reject abstract element types before publication.
   The [definition index](modules.md) compares ordered descriptions for
   generated classes and [specializations](../tests/conformance/cases/diagnostics/odr-injection-specialization.cpp)
   across source files and independent compilations. Structural
   annotations preserve reflected fields in bases, arrays and the
   active members of unions. Extend the checks to generated members
   with template dependencies across module boundaries.
   [Consteval-only function types](reflection.md#consteval-only-signatures)
   are checked in parsed and imported specializations. Exercise the
   timing of escalation when an injected definition changes a type
   after an earlier call or address expression.

## P1 · Explain and replay

The [Worker overload example](worker.md#inspecting-an-overload-set),
[specialization trace](future.md#comparing-specialization-decisions),
[template, constraint, conversion and constant evaluation events](protocol.md#semantic-observations)
and [range lifetime trace](engine.md#range-for-lifetime-observation)
use the job protocol. Excluded lookup results have separate events from
overload candidates. Follow nested implicit conversions from the
[selected function to its result](../examples/conversions.cpp).
[Unwinding events](engine.md#exception-propagation-and-unwinding)
track one exception through destructor calls, handlers and rethrows
during execution or constant evaluation.
The [layout trace](../examples/layout.cpp)
links class completion to base, member and bit-field placement.
The [constant evaluator](../examples/evaluation.cpp)
records folded values, calls, returned frames and failing probes. Event IDs belong to a single run.
Keep tracing opt-in and check that it preserves observable results.

The [analysis VM](ANALYSIS-VM.md) can record, replay and explore selected
argument orders for two to four scalar parameters or bounded
[thread schedules](protocol.md#thread-schedule-analysis). Race witnesses
link both accesses to a vector clock comparison, including byte operations
inside VM services and explicit lifetime transitions. The checked VM tracks
[explicit replacements](vm.md#explicit-replacement-and-laundering)
and can explain stale pointers after [partial storage reuse](../tests/conformance/cases/vm/launder-overlap-tail.cpp).
The VM distinguishes [nested storage providers](../tests/conformance/cases/library/launder-nested-provider.cpp)
from the objects they contain. [Implicit object analysis](protocol.md#implicit-object-analysis)
explores candidate element lifetimes when an assignment switches a
union to an array member, and binary implicit-creation choices for
allocations (`malloc`, `operator new`, `operator new[]` up to 64 bytes)
and raw byte copies (`memcpy`, `memmove` up to 64 bytes). Keep model
limitations and resource exhaustion separate from violations.

## P2 · Compare experimental wording

The [future dialect](future.md) separates experimental runs from
standard-mode evidence. P1280R0, R1 and R2 have distinct library profiles.
The resolver checks dependencies, conflicts and competing revisions,
including when reloading CFIR. Add more isolated revisions with explicit
tests for the proposed wording and preserve both requested and resolved
profiles. The optional [CWG 3189 resolution](future.md#dated-issue-resolutions)
compares union destructor rules with the N5050 baseline. The
[conflict test](future.md#historical-race-wording) can use draft wording
or the CWG 1953 correction on identical thread schedules. Continue
isolating individual corrections and historical wording.
