/* cf-test
purpose = "Reverse a sized subrange of reverse iterators to a forward subrange with the original endpoints"
clauses = ["range.reverse.overview", "range.subrange"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{1, 40, 2};
  r::subrange s(std::make_reverse_iterator(a + 3),
                std::make_reverse_iterator(a + 1));
  auto v = s | std::views::reverse;
  static_assert(std::same_as<decltype(v), r::subrange<int*>>);
  return v.size() == 2 ? *v.begin() + v.back() : 0;
}
