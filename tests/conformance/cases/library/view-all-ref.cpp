/* cf-test
purpose = "Deduce a borrowed ref_view of an array and modify through it"
clauses = ["range.ref.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{40, 2};
  r::ref_view s(a);
  static_assert(r::borrowed_range<decltype(s)>);
  s.front() += 2;
  return *a;
}
