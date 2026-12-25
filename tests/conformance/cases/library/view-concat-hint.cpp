/* cf-test
purpose = "Sum approximate sizes without requiring exact sizes or traversal."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
struct Stop {
  int *p;
  friend bool operator==(int *x, Stop s) { return x == s.p; }
};
struct R {
  int data[2];
  int *begin() { return data; }
  Stop end() { return {data + 2}; }
  unsigned reserve_hint() const { return 40; }
};
int main() {
  R r{};
  int a[]{7, 9};
  const auto v = std::views::concat(a, r);
  static_assert(!std::ranges::sized_range<decltype(v)>);
  return v.reserve_hint();
}
