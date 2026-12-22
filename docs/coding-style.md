# Code Conventions

The compiler uses C++23. `.clang-format` inherits LLVM's formatting rules, `.clang-tidy` checks the naming of this project in `src/`.

| Purpose | Spelling |
|---|---|
| Classes, structs, enums, and type aliases | `UpperCamelCase`, for example `TemplateMatch` |
| members, functions, local variables, parameters, namespaces | `snake_case`, such as `template_depth`, `read_file` |
| Data members of a class | Do not add a trailing underscore and do not use the `m_` prefix. |
| Enumeration values | PascalCase, preserving conventional architecture names and instruction names |

Standard names, ABI symbols, command-line options, and JSON keys in the standard library are spelled according to their respective specifications and protocols. Identifiers in generated code are modified only where necessary.

* Prefer value semantics, RAII, range algorithms, and containers with clear ownership. Use `std::string_view` for read-only text parameters when the lifetime permits.
* Use `std::optional<T>` when a query has no matching items and no reason needs to be explained. Use `Result<T>`, which is `std::expected<T, Error>`, when the failure reason needs to be passed. Use `Result<void>` when the operation succeeds and no payload is available. The caller checks the status first, and error results retain the original diagnostic code and location.
* When a recursive descent parser encounters an unrecoverable diagnostic, it can use `Error` to expand the call stack of the current translation unit. VM traps must also carry source location and call stack information. Do not rely on catching arbitrary standard exceptions to determine a normal lookup failure.
* Error handling within the tool and the C++ exception semantics of the program being compiled are tested separately. Library functions throw the corresponding exceptions as required by the standard.

Run `make format` for unified formatting and `make -j4 style` for validation. The executables can be specified using `CLANG_FORMAT` and `CLANG_TIDY`, with the project currently verified against version 19. Both are development checking tools. In diagnostic tests, line and column positions, macro whitespace, and encoding may be part of the test case content, so the automatic formatting scope includes only implementations, library headers, and examples.
