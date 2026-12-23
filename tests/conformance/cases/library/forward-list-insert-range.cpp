/* cf-test
purpose = "Return the last inserted element from range insertion."
clauses = ["forward.list.modifiers"]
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
  std::forward_list<int> a{1, 3};
  int b[] = {20, 22};
  auto p = a.insert_range_after(a.begin(), b);
  return p == std::next(a.begin(), 2) ? *p + *std::next(a.begin()) : 1;
}
