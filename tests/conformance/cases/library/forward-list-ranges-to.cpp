/* cf-test
purpose = "Convert a composed range view into a node sequence."
clauses = ["forward.list.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202,__cpp_lib_ranges_to_container = 202202}
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <ranges>
int main() {
  int a[] = {15, 20, 22, 41};
  auto r = a | std::views::drop(1) | std::views::take(2);
  auto l = std::ranges::to<std::forward_list<int>>(r);
  return l.front() + *std::next(l.begin());
}
