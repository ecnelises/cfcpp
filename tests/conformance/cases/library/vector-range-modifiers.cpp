/* cf-test
purpose = "Replace, insert and append elements with range overloads."
clauses = ["vector.modifiers"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <vector>
#include <type_traits>
int main() {
  int a[] = {40, 2};
  std::vector<int> v;
  v.append_range(a);
  int b[] = {3, 4};
  v.assign_range(b);
  if (v.size() != 2 || v[1] != 4)
    return 1;
  auto p = v.insert_range(v.begin() + 1, a);
  return p == v.begin() + 1 ? *p + p[1] : 2;
}
