/* cf-test
purpose = "Keep element addresses when the appended elements fit in reserved storage."
clauses = ["vector.modifiers","vector.capacity"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <vector>
#include <type_traits>
struct Stop {
  int *p;
  friend bool operator==(int *i, Stop s) { return i == s.p; }
};
struct R {
  int *p;
  int *begin() { return p; }
  Stop end() { return {p + 2}; }
  unsigned reserve_hint() const { return 3; }
};
int main() {
  static_assert(!std::ranges::sized_range<R>);
  int a[] = {40, 2};
  R r{a};
  std::vector<int> v(std::from_range, r);
  v.reserve(4);
  int *p = v.data();
  v.append_range(r);
  return p == v.data() ? *p + v.back() : 1;
}
