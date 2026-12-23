# Implementation and Verification Scope

This project is based on the publicly available working drafts [N4861](https://timsong-cpp.github.io/cppwp/n4861/), [N4950](https://timsong-cpp.github.io/cppwp/n4950/), and [N5050](https://timsong-cpp.github.io/cppwp/n5050/). Each version has its own language configuration, feature conditions, header file list, and clause numbering. Discrepancies may exist between the working drafts and the official published text or subsequent defect reports.

## How to assess coverage

1. Perform `cfcpp-check --matrix file.cpp` on a specific program to verify whether each version can be translated. The compiler may still miss diagnoses or generate incorrect code even when it accepts a program.
2. For a specific library facility, consult the [target library implementation](../lib/c++/include) and the [library test cases](../tests/conformance/cases/library). `cfcpp-check --headers` independently includes each header twice, translates it, and verifies its IR for the chosen edition. `accepted` records whether the check passes. Some headers still lack types, overloads, constraints, semantics, or complexity guarantees.
3. Use the rules in the [test guide](../tests/conformance/README.md) to interpret each clause test. The machine-readable report records the configured compiler, runtime library, and test source snapshot. It distinguishes native execution, Linux user-mode emulation, CPU emulation, C interface models, and the checked VM. Retain each result when the same input runs at multiple optimization levels.
4. Reference differences are evaluated independently according to the specification. The absence of registered expected failures only indicates that there are no corresponding failures currently being tracked in the current test case. Clauses for which tests have not yet been written are not automatically included in the denominator.

## Current implementation

| Hierarchy | Current support | Remaining implementation and verification |
|---|---|---|
| Lexical and Preprocessing | [UTF-8, identifiers, NFC and named characters](unicode.md), macro expansion, conditional inclusion, dependency tracking, user-defined literals, and partial C++23/26 preprocessing capabilities | Extreme cases of stringization and concatenation, other source file encodings, boundary diagnostics, and system header compatibility across platforms |
| Syntax and Semantics | Scopes, template deduction and specialization, constraints, [class layout and bit-fields](layout.md), inheritance, virtual calls, explicit object parameters, RTTI, exceptions, [coroutines](coroutines.md), lambdas, structured bindings, constant evaluation, and default comparisons | Two-phase lookup for templates, complete access and overload resolution rules, special members, various declarators, and new C++26 language features |
| Modules | [Named modules, partitions, header units, standard modules, and standalone compilation](modules.md) | Cross-unit ODR, full declaration reachability, entity attachment, and template semantics |
| Frontend and middle end | [frontend tree](../src/front/ast.hpp), [CFIR](../src/ir/ir.hpp), validation, control flow graph, dominance relations, constant propagation, partial store forwarding, and dead code elimination | Whole object semantics, interprocedural analysis, alias analysis, vectorization, and more systematic optimization verification |
| Native backends | [Three instruction encoders and three target file writers](../src/backend), scalar integers, pointers, binary32 and binary64, [variadic arguments](varargs.md), partial atomic operations | Full platform ABI coverage, vector and aggregate argument passing, long double precision, cross-compiler class object passing, TLS, exception interoperability, and debugging and unwinding information |
| Standard Library | Proprietary headers, fundamental types and algorithms, selected containers, [bitset](../lib/c++/include/bitset), `span`, basic range views, [generators](coroutines.md), [dynamic allocation](allocation.md), [polymorphic memory resources](memory-resources.md), [strings, views, and numeric conversions](strings.md), [files and formatted input/output](cstdio.md), printing, and atomic operations | Interfaces, ranges, concurrency, locales, streams, file systems, dynamic memory, and exception guarantees in most headers and many existing headers |
| Runtime Environment | Linux glibc sysroot tooling, Windows UCRT imports and Darwin libSystem interfaces, standalone VM | Full-platform libc interfaces, all CRT entry points, real-device testing on Windows and Darwin systems, and multithreaded scheduling with data race checking |

The native exception implementation has its own exception state and cleanup conventions, with each generated exception pool storing up to 16 active exception records and lacking thread isolation. Cross-compiler C++ name mangling, type layout, calling conventions, and exception handling are not yet fully compatible. When interacting with external code, it is advisable to first verify the specific `extern "C"` signatures and target library dependencies.

## Source location

The `current()` of [`std::source_location`](../lib/c++/include/source_location) uses the presumed file name and line number after preprocessing. The column for an explicit call is the position of the left parenthesis, with the first column being 1. Macro expansions use the expansion location. Inside a function, the function name is used without the outer scope; outside a function, an empty string is used. For default construction, the line and column are zero, and both strings are empty.

When referring to default arguments, the [frontend](../src/front/source_location.cpp) retains the name lookup results from the declaration and rebinds the `current()` that appear directly within them. Default member initializers use the location of the definition of the selected constructor or the location of aggregate initialization. `current()` called from other function bodies retain the location within that function. Implicitly generated default constructors use the location of the class definition.

## Conformance requirements

Standard diagnostic rules, non-well-formed programs requiring no diagnostics, implementation-defined behavior, unspecified behavior, undefined behavior, and C++26 error behavior should be handled separately. Tests do not determine expectations solely based on the results of a specific host compiler, nor do they specify portable native execution output for programs with undefined behavior. The criteria for determining check modes are detailed in the [VM documentation](vm.md).

A complete implementation of the language and libraries must fulfill the specification and observable behavior item by item, including ABI and runtime environment conditions. Even if a finite sample passes entirely, it cannot prove that the implementation is correct for any arbitrary legal input. The current project still has clearly unimplemented capabilities and cannot be used as proof of full conformance or for production toolchain certification.
