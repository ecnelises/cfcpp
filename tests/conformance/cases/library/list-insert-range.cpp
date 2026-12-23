/* cf-test
purpose = "Return the first new element from range insertion."
clauses = ["list.modifiers"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> a{1, 22};
  int b[] = {20, 2};
  auto p = a.insert_range(std::next(a.begin()), b);
  return p == std::next(a.begin()) && a.size() == 4 ? *p + a.back() : 1;
}
