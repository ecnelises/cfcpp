/* cf-test
purpose = "Reserve an approximate size when the range has no exact size."
clauses = ["range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_ranges_to_container = 202202}
*/
#include <ranges>
#include <vector>
#include <type_traits>
struct Stop {
  int *p;
  friend bool operator==(int *x, Stop s) { return x == s.p; }
};
struct Input {
  int a[2] = {20, 22};
  int *begin() { return a; }
  Stop end() { return {a + 2}; }
  unsigned reserve_hint() const { return 7; }
};
struct Values {
  int a[7];
  int n = 0;
  int cap = 0;
  void reserve(std::size_t x) { cap = x; }
  std::size_t capacity() const { return cap; }
  std::size_t max_size() const { return 7; }
  int *begin() { return a; }
  int *end() { return a + n; }
  void emplace_back(int x) { a[n++] = x; }
};
int main() {
  Input x;
  static_assert(!std::ranges::sized_range<Input>);
  auto v = std::ranges::to<Values>(x);
  return v.cap == 7 ? v.a[0] + v.a[1] : 1;
}
