/* cf-test
purpose = "Generate pointer values over an array and dereference the endpoints"
clauses = ["range.iota.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
int main() {
  int a[]{42, 2};
  r::iota_view s(a, a + 2);
  static_assert(r::random_access_range<decltype(s)>);
  return *s.back() + *s.front() - s.size();
}
