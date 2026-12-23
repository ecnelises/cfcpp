/* cf-test
purpose = "Deduce a container from a range and preserve traversal order."
clauses = ["forward.list.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {20, 22};
  std::forward_list l(std::from_range, a);
  static_assert(std::is_same_v<decltype(l), std::forward_list<int>>);
  return l.front() + *std::next(l.begin());
}
