// Materialize the active C++ initializers with the reference compiler.
// This keeps adjacent string literals, escapes and conditional sections
// under the same rules as the upstream libc++abi test.
#include <cstdio>

static const char *const cases[][2] = {
#include "DemangleTestCases.inc"
};

int main() {
  for (const auto &row : cases)
    if (!row[0] || !row[1] || std::puts(row[0]) < 0 || std::puts(row[1]) < 0)
      return 1;
  return std::fflush(stdout) ? 2 : 0;
}
