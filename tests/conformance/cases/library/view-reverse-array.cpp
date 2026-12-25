/* cf-test
purpose = "Reverse an array by reference with class template argument deduction and a const view"
clauses = ["range.reverse.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{11, 29};
  const r::reverse_view v(a);
  static_assert(std::same_as<decltype(v.base()), r::ref_view<int[2]>>);
  static_assert(r::random_access_range<decltype(v)>);
  static_assert(!r::contiguous_range<decltype(v)>);
  *v.begin() += 2;
  return v.size() == 2 && v.end().base() == a ? v.front() + v.back() : 0;
}
