/* cf-test
purpose = "Decay an array into the contained pointer through the single adaptor"
clauses = ["range.single.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
constexpr int test() {
  int a[]{42};
  auto v = std::views::single(a);
  static_assert(std::same_as<decltype(v), r::single_view<int *>>);
  return **v.begin();
}
static_assert(test() == 42);
int main() { return test(); }
