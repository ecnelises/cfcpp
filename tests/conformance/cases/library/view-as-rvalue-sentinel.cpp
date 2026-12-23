/* cf-test
purpose = "Use move_sentinel with a distinct underlying sentinel."
clauses = ["range.as.rvalue.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_as_rvalue = 202207}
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
  auto v = r | std::views::as_rvalue;
  static_assert(!std::ranges::common_range<decltype(v)>);
  static_assert(std::is_same_v<decltype(v.end()), std::move_sentinel<End>>);
  int sum = 0;
  for (int x : v)
    sum += x;
  return sum;
}
