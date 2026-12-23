/* cf-test
purpose = "Reject a range whose elements cannot initialize map entries."
clauses = ["map.modifiers"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <map>
void f(std::map<int, int> &m) {
  int a[] = {1};
  m.insert_range(a); // cf-fail
}
