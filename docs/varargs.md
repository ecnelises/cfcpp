# Ellipsis parameters and calling conventions

`<cstdarg>` provides `std::va_list`, `va_start`, `va_arg`, `va_copy`, and `va_end`. `<stdarg.h>` also introduces `va_list` in the global scope. Call sites follow the default promotions of [expr.call](https://timsong-cpp.github.io/cppwp/n5050/expr.call#12), including integral promotions for narrow integers and bit-fields, `float` to `double`, `nullptr` to `void*`, and array-to-pointer and function-to-pointer conversions. Direct calls, function pointers, and member function pointers use the same rules.

C++20 and C++23 require the second argument of `va_start(ap, last)` to specify the last named parameter. [N4950](https://timsong-cpp.github.io/cppwp/n4950/cstdarg.syn) specifies restrictions on parameter types and references. C++26 provides `__STDC_VERSION_STDARG_H__ == 202311L` according to [N5050](https://timsong-cpp.github.io/cppwp/n5050/cstdarg.syn), allowing `va_start(ap)` and discarding any subsequent preprocessing arguments.

~~~cpp
#include <cstdarg>

int sum(int n, ...) {
  std::va_list ap;
  va_start(ap, n);
  int value = 0;
  for (int i = 0; i < n; ++i)
    value += va_arg(ap, int);
  va_end(ap);
  return value;
}

int main() { return sum(3, 20, 21, 1); }
~~~

## CFIR

When the `extra` of `call` and `indirect` is zero, the call is made with fixed arguments. If non-zero, it equals the number of fixed actual arguments plus one, accounting for the implicit return address parameter and the implicit object parameter. The function address at the beginning of an indirect call is not counted. `variadic_types` records the type names of anonymous actual arguments after promotion in the order they are passed. The validator checks the field length and the fixed argument bounds for known direct calls.

| Instruction | Operands | Effects |
|---|---|---|
| `va_start` | List address | Initialization lists in variadic functions. `imm=1` Marks calls that do not satisfy the last named parameter requirement in the old version |
| `va_copy` | Destination list address, source list address | Initialize the independent list according to the current position of the source list |
| `va_arg` | List address | Reads a value and advances, `symbol` records the requested C++ type. Must be executed even when the result is discarded |
| `va_end` | List address | End the current traversal |

The library uses `va_arg` with `imm=1` to read string inputs to formatted
output. This form requires a pointer result and a `symbol` of `char const*`
or `wchar_t const*`. It also accepts a mutable array of the corresponding
character type after decay. Ordinary `va_arg` retains the usual type checks.

## Target layout

| Objective | `sizeof(std::va_list)` | Read parameter path |
|---|---|---|
| x86-64 Linux | 24 | In the SysV ABI, the two offsets index the general-purpose register and SSE save areas, respectively, and upon overflow, stack parameters are read. |
| AArch64 Linux | 32 | The AAPCS64 stack pointer, the end addresses of the two save areas, and two signed offsets |
| RISC-V Linux | 8 | LP64D anonymous arguments are passed according to the integer convention, and the remaining argument registers are saved before the stack parameters. |
| AArch64 Darwin | 8 | Retrieve values from the aligned anonymous stack parameter area according to platform conventions |
| x86-64 Windows | 8 | Floating-point arguments are also passed in the corresponding general-purpose registers using the register argument slots reserved by the caller. |
| AArch64 Windows | 8 | Variable-argument functions receive parameters using the integer convention, save the remaining general-purpose registers, and continue in the stack area. |
| VM | 8 | Object pointers with source information, tracking call frames and cursor positions |

The VM reports corresponding errors for uninitialized, double-initialized, post-termination access, unpaired `va_end`, list exhaustion, and value type mismatches. It preserves values that can be represented as both signed and unsigned integers, as well as character pointers and `void*`, according to C rules. The values of pointer arguments retain their original object provenance. Checks rely on type names provided by the frontend; when external hand-written IR omits type information, only IR types can be compared. The unspecified state resulting from all external functions modifying the list is not modeled.

## Validation and Restrictions

`make abi ABI_REFERENCE=clang++-19` Two compilers are used to translate [both sides of the same test case](../tests/abi/varargs.cpp), which are then linked to bidirectionally pass integers, floating-point numbers, pointers, and lists with partially consumed actual arguments. Each target combines the `-O0` and `-O2` from both sides. The report is written to `build/abi.json`. The reference compiler is involved only in testing. Full target execution requires Clang with cross-target support, GNU ld, LLD, platform drivers, QEMU user mode, and Python Unicorn. Select one target with `ABI_FLAGS="--targets aarch64-darwin"` on Apple Silicon or `ABI_FLAGS="--targets x86_64-linux"` on x86-64 Linux. Use `--ld=/path/to/lld` in `ABI_FLAGS` to repeat the Darwin comparison with LLD. See the [test manual](../tests/conformance/README.md) for cross-platform execution boundaries.

Both [Windows x64 profiles](windows.md#x64-records-and-variadic-calls)
exchange eligible small records through ellipsis. The two-compiler test
reads eight-byte pairs and indirect twelve-byte records from the same
list in both directions. It also exercises one-, two-, three-, four-
and eight-byte records in named arguments. Other targets use the
compiler's indirect representation for classes. Mixed-object tests on
those targets cover scalars and lists. Classes with non-trivial copy,
move or destruction through ellipsis are conditionally supported in C++
and currently rejected here. The representation of `long double` remains
constrained by the target floating-point implementation.
