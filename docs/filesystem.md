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
