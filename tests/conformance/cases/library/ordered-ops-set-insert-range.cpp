/* cf-test
purpose = "Insert an unsorted range with duplicate keys."
clauses = ["set.overview","associative.reqmts"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <set>
int main() {
  int a[] = {22, 20, 22};
  std::set<int> s;
  s.insert_range(a);
  return s.size() == 2 ? *s.begin() + *s.rbegin() : 0;
}
