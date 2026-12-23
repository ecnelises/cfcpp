/* cf-test
purpose = "The C null pointer constant and pointer difference types agree with their C++ operations."
clauses = ["support.types.nullptr","support.types.layout"]
mode = "run"
result = 42
hosted = false
*/
#include <cstddef>
#include <type_traits>
static_assert(std::is_same_v<std::nullptr_t, decltype(nullptr)>);
static_assert(std::is_same_v<std::size_t, decltype(sizeof(char))>);
static_assert(std::is_standard_layout_v<std::max_align_t> &&
              std::is_trivially_copyable_v<std::max_align_t>);
static_assert(alignof(std::max_align_t) >= alignof(long double));
int main() {
  int a[3]{};
  int *p = NULL;
  std::ptrdiff_t n = (a + 2) - a;
  return p == nullptr ? 40 + n : 0;
}
