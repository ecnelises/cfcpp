/* cf-test
purpose = "Keep the full array type in a constexpr lvalue adaptation"
clauses = ["range.all","range.ref.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
constexpr int f() {
  int a[]{40, 2};
  auto s = std::views::all(a);
  static_assert(std::same_as<decltype(s), r::ref_view<int[2]>>);
  return s[0] + s[1];
}
static_assert(f() == 42);
int main() { return f(); }
