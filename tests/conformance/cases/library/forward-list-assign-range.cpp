/* cf-test
purpose = "Replace all nodes from a range."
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
  std::forward_list<int> l{3, 4, 5};
  l.assign_range(a);
  return std::distance(l.begin(), l.end()) == 2
             ? l.front() + *std::next(l.begin())
             : 1;
}
