/* cf-test
purpose = "Reserve the size of a sized source before the first insertion."
clauses = ["range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_to_container = 202202}
*/
#include <ranges>
#include <vector>
#include <type_traits>
struct Values {
  using value_type = int;
  int a[3];
  int n = 0;
  int cap = 0;
  void reserve(std::size_t x) { cap = x; }
  std::size_t capacity() const { return cap; }
  std::size_t max_size() const { return 3; }
  int *begin() { return a; }
  int *end() { return a + n; }
  void push_back(int x) { a[n++] = x; }
};
int main() {
  int a[] = {20, 22};
  auto v = std::ranges::to<Values>(a);
  return v.cap == 2 ? v.a[0] + v.a[1] : 1;
}
