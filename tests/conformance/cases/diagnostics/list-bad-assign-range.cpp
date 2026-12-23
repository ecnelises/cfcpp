/* cf-test
purpose = "Exclude non-ranges from assign_range."
clauses = ["list.cons"]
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
  std::list<int> l{42};
  l.assign_range(3); // cf-fail
}
