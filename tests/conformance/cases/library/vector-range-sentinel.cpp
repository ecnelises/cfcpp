/* cf-test
purpose = "Accept a range whose sentinel differs from its iterator."
clauses = ["vector.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <vector>
#include <type_traits>
struct End {
  int *p;
  friend bool operator==(int *p, End e) { return p == e.p; }
};
struct R {
  int *p;
  int *begin() { return p; }
  End end() { return {p + 2}; }
};
int main() {
  int a[] = {40, 2};
  R r{a};
  std::vector<int> v(std::from_range, r);
  return v.front() + v.back();
}
