/* cf-test
purpose = "Traverse a non-common range through a const iterator."
clauses = ["range.as.const.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_as_const = 202207}
*/
#include <ranges>
#include <type_traits>
#include <iterator>
struct End {
  int *p;
  friend bool operator==(int *i, End e) { return i == e.p; }
};
struct R {
  int *p;
  int *begin() { return p; }
  End end() { return End{p + 2}; }
};
int main() {
  int a[] = {2, 40};
  R r{a};
  auto v = r | std::views::as_const;
  static_assert(!std::ranges::common_range<decltype(v)>);
  static_assert(std::ranges::constant_range<decltype(v)>);
  int sum = 0;
  for (auto &x : v)
    sum += x;
  return sum;
}
