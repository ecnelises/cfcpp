# File systems

## Paths

[`<filesystem>`](../lib/c++/include/filesystem) uses a native string for
each [path](https://timsong-cpp.github.io/cppwp/n4950/fs.class.path).
Linux, Darwin and the VM store bytes. Windows stores UTF-16 code units
and accepts both slash directions. The Windows parser recognizes
drive-relative paths, rooted drive paths and network shares. The native
and generic input grammars use the same parser. Converting a path to a
generic string uses forward slashes and collapses repeated separators
outside the root name.

The [component parser](../lib/c++/include/__cf/path_parts) uses offsets
in the original string. A trailing separator after a filename contributes
an empty final component. The iterator can reach it from either direction.
Ordering and hashing use components, so different native spellings can
compare equal. Case and Unicode normalization are preserved.
[Lexical operations](../lib/c++/include/__cf/path_lexical) do not touch
the file system or follow symbolic links.

On Windows the root-directory component preserves a run of separators
in its native representation. Normalization reduces the run to one
backslash. A stream suffix such as `:preview.txt` remains in `filename()`.
For `report.csv:preview.txt` the stem is `report`, the extension is `.csv`
and replacing it with `.log` yields `report.log`. A colon in a POSIX
filename has no special meaning.

When both paths have a `\\?\` drive prefix, relative path generation
compares the drive paths after removing that prefix. This matches the
tested MSVC behavior for an [open library issue](https://cplusplus.github.io/LWG/issue3699).
Embedded drive names in other relative components remain invalid.

Conversions between character types use UTF-8, UTF-16 and UTF-32.
The locale-taking constructors decode narrow strings using the supplied
`codecvt` facet. The native string can hold ill-formed sequences.
Conversions requiring decoding report a `filesystem_error` on invalid
input. C++26 [display and formatting](../lib/c++/include/__cf/path_format)
can replace invalid characters for output. Debug formatting escapes
native code units before conversion. Windows uses UTF-8 for narrow paths
independently of the process ANSI code page.

Run `make path-diff` on Linux to compare the project and host libraries.
The [probe](../tests/path-oracle.cpp) walks paths forward and backward
and checks observers, normalization, relative paths, ordering and
modifications. It compares the native result of each mutation and
reparses that result before comparing generic output. This avoids
depending on a library's cached boundaries for repeated leading slashes.
Set `PATH_FLAGS='--count 20000'` to increase the random sample.
The [Windows probe](windows.md#path-comparisons) uses UTF-8 to transmit
native path spellings and checks generic conversion separately.

## Directories and operations

A [directory entry](../lib/c++/include/__cf/directory_entry) stores a
path. Attribute observers query the file on each call. Constructing or
refreshing an entry checks the link itself. Iteration obtains filenames
directly from the directory stream, which can include dangling links.
Copies of an input iterator share the stream. Postincrement saves the
previous entry, so `*it++` still refers to the previous filename.

[Recursive iteration](../lib/c++/include/__cf/recursive_directory_iterator)
maintains a stack of parent iterators. A successful descent opens one
handle for the new directory. `pop` closes a level and resumes at the
parent's next sibling. The default walk treats symbolic links as leaves.
Following directory links can revisit a directory. Callers can use
`disable_recursion_pending` to prune a subtree before advancing.

[Queries](../lib/c++/include/__cf/fs_queries) distinguish a missing path
from a failed status lookup. For example, `status(p, ec)` reports
`not_found` and sets the error code for a missing file. The free function
`exists(p, ec)` returns false and clears the code in this case. Throwing
overloads keep their path arguments in the exception. Weak canonicalization
resolves the existing prefix before normalizing the remaining components.

[Copying](../lib/c++/include/__cf/fs_copy) compares file identities before
truncating a destination. It transfers bytes in 8 KiB blocks and applies
the basic permission bits. New files use exclusive creation. Directory
copies check for cycles among active ancestors. They visit just one level
by default. [Recursive removal](../lib/c++/include/__cf/fs_modify) uses
an explicit postorder stack with one open search handle at a time.
These are path-based operations. Concurrent changes to the directory
structure between inspecting a name and using it can invalidate the
result. The implementation provides no transactional guarantees.

## Platform details

* The [VM](cstdio.md#the-file-model-of-the-vm) shares file identities
  between C streams, C++ file buffers and filesystem operations. Its
  paths and environment are isolated from the host.
* [Linux and Darwin](../lib/c++/include/__cf/fs_posix) use libc. The
  `stat` and directory entry declarations account for differences between
  glibc x86-64, glibc AArch64 and RISC-V, and Darwin arm64. Times use
  seconds and a nonnegative nanosecond remainder. Permission requests
  when creating directories are subject to the process creation mask.
* [Windows](../lib/c++/include/__cf/fs_windows) uses wide system calls
  and the [volume serial number and file index](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/ns-fileapi-by_handle_file_information)
  for identity. Timestamps use 100 ns units since 1601. The read-only
  attribute controls all three write permission bits. The implementation
  does not translate access control lists. Symbolic links and junctions
  are read from [reparse records](https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ntifs/ns-ntifs-_reparse_data_buffer).
  Creation can require developer mode or a specific privilege.
  [File streams and filesystem operations](../lib/c++/include/__cf/windows_path)
  resolve long names before adding the Windows
  [extended-length prefix](https://learn.microsoft.com/en-us/windows/win32/fileio/maximum-file-path-limitation).
  The original path and relative symbolic link targets retain their spelling.
  [Recursive creation and weak canonicalization](../tests/conformance/cases/library/filesystem-exact-parent.cpp)
  walk the original native prefixes below the volume or share. A verbatim
  drive prefix stays attached to the drive during the walk. This preserves
  components whose trailing spaces or periods affect file identity.
  Device paths, unusual reparse tags, remote shares and file identity on
  ReFS have limited coverage.

File time values use signed 64-bit nanoseconds relative to the Unix epoch.
An out-of-range last write time reports an overflow error. The target
file system can round timestamps to its own resolution. The library omits
extended attributes, ownership, sparse extent preservation and alternate
data streams when copying files.

## Checks

`python3 tests/run.py build/bin Source.test_filesystem_tree` exercises
[1,024 binary copies and 128 directory levels](../tests/programs/filesystem_tree.cpp)
in an isolated working directory at both optimization levels. On Windows
the harness checks link privileges first and expects the corresponding
error code if the host denies link creation.
`python3 tests/conformance/run.py --bin build/bin --filter /filesystem-`
also checks negative results, directory ranges and timestamps.
Cases with `filesystem_links = true` [probe native Windows link privileges](../tests/conformance/runner/links.py)
in the test directory before translation. The JSON observation lists
`denied_links`. If Windows rejects hard links with access denied or
symbolic links with privilege not held, the case checks that the library
reports the corresponding error and leaves no link. Other operations on
the tree still run. The VM and the emulators exercise successful creation
independently of the host account.
The [test model](../tests/filesystem_model.py) decodes file system calls
from Mach-O and PE binaries in Unicorn. These tests check ABI argument
passing, record offsets and the library's interpretation of simulated OS
responses. The native Windows tests also exercise long paths with the
system long path setting disabled.
