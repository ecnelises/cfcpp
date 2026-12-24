# Files and Formatted Input/Output

[`<cstdio>` declarations](../lib/c++/include/cstdio) compared against [N4861](https://timsong-cpp.github.io/cppwp/n4861/cstdio.syn), [N4950](https://timsong-cpp.github.io/cppwp/n4950/cstdio.syn), and [N5050](https://timsong-cpp.github.io/cppwp/n5050/cstdio.syn). The compatibility header [stdio.h](../lib/runtime/include/stdio.h) exposes the corresponding names in the global namespace. C++26 mode defines `__STDC_VERSION_STDIO_H__` and `_PRINTF_NAN_LEN_MAX`. The availability of these declarations and the behavior of the linked runtime implementation must be verified separately.

## Native target

| Runtime Environment | Standard Streams and Variable Arguments |
|---|---|
| Linux glibc | References three external pointers, using the file and formatting functions from glibc |
| Darwin libSystem | Read `__stdinp`, `__stdoutp`, and `__stderrp` via relocations using the GOT page and intra-page offset in Mach-O. |
| Windows UCRT | Get standard streams from `__acrt_iob_func`. The [inline entry points](../lib/c++/include/__cf/ucrt_stdio) pass the list, options, capacity, and locale to `__stdio_common_v*`. |

Native behavior depends on the target libc version. For example, C23 binary integer conversion may not be available in older system libraries, UCRT's `%n` output is restricted by default, and text-mode newline translation is platform-dependent. `FILE` is used only as an opaque handle. The existing `fpos_t` layout is selected based on the target. Non-ASCII multibyte conversion, stream redirection, observable buffering timing, and platform-specific extensions have not yet been fully verified.

## Wide streams

The [wide interface](https://timsong-cpp.github.io/cppwp/n5050/cwchar.syn)
uses the same opaque file handles on all targets. The library records
the first orientation and keeps wide conversion state alongside the
handle. A positive argument to `fwide` selects wide operations on an
unoriented stream, a negative one selects byte operations and zero queries
the current state. Reopening a stream clears its orientation. The table
drops the handle on close.

The first wide operation selects the external encoding for the stream.
C functions use the current [C character locale](multibyte.md#locale-selection).
C++ wide standard streams select UTF-8 when they establish the orientation.
Changing the locale later leaves this choice intact. Wide lookahead and
pushback are shared by the two interfaces. A successful seek or position
restore discards pushed characters. A decoding error sets the error
indicator and `EILSEQ`. Both `clearerr` and `rewind` clear the indicator.

[Wide output](../lib/c++/include/__cf/wide_print) measures field widths
and string precision in wide characters. A narrow string argument is
decoded in the current locale, independently of the stream encoding.
The destination capacity of `swprintf` includes the terminator. Exhausting
the buffer returns a negative result. [Wide input](../lib/c++/include/__cf/wide_scan)
retains one lookahead character and handles width, suppression, scansets
and length modifiers. These paths implement C++26 binary conversions and
the `wN` and `wfN` integer modifiers independently of target CRT support.

One stream lock covers each wide operation, including all characters of a
formatted field. Operations through a foreign CRT or a separate executable
do not share the orientation table. The implementation supports stateless
ASCII and UTF-8. Wide C input on a 16-bit target cannot represent a
supplementary character in a single unit. Locale-specific numeric
punctuation, stateful encodings and the exact positions of arbitrary pushed
characters are outside the current model.

## The file model of the VM

The [guest namespace](../src/ir/vm_files.cpp) maps resolved names to
shared file objects. A path can contain up to 4,095 bytes and a component
up to 255 bytes. Resolution follows at most 40 symbolic links and
interprets `..` relative to the resolved directory. Renaming a subtree
also moves the current directory and live directory streams beneath it.
An open directory retains its identity if a new directory replaces its
name. Owner permission bits control access. The guest models one user
with a fixed creation mask of `0022`. It omits devices, ACLs and mounts.

The [directory interface](../src/ir/vm_directory.cpp) encodes LP64
Linux records directly. A read through a stale or closed directory
handle triggers `E.vm.ub.directory`. The VM can retain up to 65,536
names, including the two initial directories.

* Each execution starts in its own root directory with an empty `/tmp` and an empty environment. All names resolve within the guest. A file can be associated with multiple streams, each having independent offsets, unget bytes, end-of-file and error flags. After deleting the name, the opened streams can still access the original data. The data budget is reclaimed when the last reference disappears.
* Standard input is taken from the input provided on the command line, while the output and error streams are written to `stdout` and `stderr` in the result, respectively. Data in the streams is immediately visible. `setbuf` and `setvbuf` check some parameters and the calling order, and the VM does not borrow the caller's buffers.
* The object, the content of the written file, the path, and the output are counted toward `--memory`. Resource exhaustion is reported as `E.vm.limit`. This budget does not include all host overhead. By default, one byte of backtracking is allowed; to change an update stream from write to read, it must first be flushed or seeked, and to change it from read to write, it must first be seeked or encounter end-of-file during input.
* Streaming input and string input share the same scanning logic. The VM uses the C locale and handles common integer, floating-point, and character conversions according to field width, assignment suppression, scan sets, and length modifiers. Formatting functions read object parameters directly. When variable argument metadata is preserved, it also checks for differences such as `long` and `long long`, as well as the types pointed to by pointers. The byte formatting functions in the VM limit wide character conversion to basic ASCII, and gaps remain in floating-point representation, special values, precision limits, and unspecified behavior.

~~~sh
printf '%s\n' '#include <cstdio>' \
    'int main() { int n = 0; if (std::scanf("%d", &n) != 1) return 1;' \
    '  std::fprintf(stderr, "read %d\n", n); return n; }' |
  cfcpp --run --input=42 --json -
~~~

| Diagnostics | Replayable test cases |
|---|---|
| `E.vm.ub.stream` | [reads](../tests/conformance/cases/vm/cstdio-closed.cpp) after being closed |
| `E.vm.ub.stream-order` | [Read after write](../tests/conformance/cases/vm/cstdio-write-read.cpp) |
| `E.vm.ub.format` | [Incorrect type pointed to by pointer](../tests/conformance/cases/vm/cstdio-input-type.cpp) |
| `E.vm.ub.format-range` | [Input integer out of target range](../tests/conformance/cases/vm/cstdio-input-range.cpp) |
| `E.vm.ub.bounds` | [No space is reserved for the terminator](../tests/conformance/cases/vm/cstdio-input-buffer.cpp) |

## Verification

~~~sh
python3 tests/conformance/run.py --strict --filter 'cstdio-|print-'
python3 tests/run.py build/bin Source.test_vm_files Source.test_vm_directories Source.test_vm_stream_limits Source.test_vm_c23_formats
~~~

Normal test cases are executed in a temporary working directory, verifying return values, standard output, and error output. Negative cases involving undefined behavior are only sent to the VM, checking diagnostic codes and source code locations. Tests on Windows and Darwin use [independent Python import models](../tests/stdio_model.py). The model reads parameters from registers and the stack, verifying that machine code passes arguments according to the convention. It covers the interfaces and conversions used in the tests but cannot verify the libc behavior of the system itself.
