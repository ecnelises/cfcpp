/* cf-test
purpose = "Preserve an unsized subrange when peeling a pair of reverse iterators"
clauses = ["range.reverse.overview", "range.subrange"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <list>
namespace r = std::ranges;
int main() {
  std::list<int> a{40, 2};
  r::subrange s(a.rbegin(), a.rend());
  auto v = s | std::views::reverse;
  static_assert(std::same_as<decltype(v), r::subrange<std::list<int>::iterator>>);
  static_assert(!r::sized_range<decltype(v)>);
  return v.front() + v.back();
}
