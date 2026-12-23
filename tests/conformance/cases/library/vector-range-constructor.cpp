/* cf-test
purpose = "Construct a vector from an array during constant evaluation."
clauses = ["vector.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <vector>
#include <type_traits>
constexpr int f() {
  int a[] = {40, 2};
  std::vector<int> v(std::from_range, a);
  return v.front() + v.back();
}
static_assert(f() == 42);
int main() { return f(); }
