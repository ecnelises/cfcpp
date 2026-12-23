/* cf-test
purpose = "offsetof produces a noexcept constant reflecting the alignment of an int field."
clauses = ["support.types.layout","cstddef.syn"]
mode = "run"
result = 42
hosted = false
*/
#include <cstddef>
struct S {
  char c;
  int n;
};
static_assert(noexcept(offsetof(S, n)));
static_assert(offsetof(S, n) == alignof(int));
int main() { return offsetof(S, n) + 38; }
