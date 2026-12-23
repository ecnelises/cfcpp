/* cf-test
purpose = "Preserve iterator type in const structured binding"
clauses = ["range.subrange.access","dcl.struct.bind"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{40, 2};
  const r::subrange s(a, a + 2);
  const auto [i, j] = s;
  static_assert(std::same_as<decltype(i), int *>);
  return *i + (j - i);
}
