/* cf-test
purpose = "Preserve element order when appending a range."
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
  std::list<int> a{20};
  int b[] = {1, 22};
  a.append_range(b);
  return a.size() == 3 ? a.front() + a.back() : 1;
}
