/* cf-test
purpose = "Exclude non-ranges from prepend_range."
clauses = ["forward.list.modifiers"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <list>
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <memory>
int main() {
  std::forward_list<int> l;
  l.prepend_range(42); // cf-fail
}
