/* cf-test
purpose = "Preserve forward order when prepending several elements."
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
  int a[] = {20, 22};
  std::list<int> l{9};
  l.prepend_range(a);
  return l.front() == 20 ? l.front() + *std::next(l.begin()) : 1;
}
