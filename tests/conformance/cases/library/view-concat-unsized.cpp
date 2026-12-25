/* cf-test
purpose = "A distinct unsized final sentinel still permits jumping within the combined range."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
struct Stop {
  int* p;
  friend bool operator==(int* i, Stop s) { return i == s.p; }
};
int main() {
  int a[]{20}, b[]{9, 22};
  auto tail = std::ranges::subrange(b, Stop{b+2});
  auto v = std::views::concat(a, tail);
  static_assert(std::ranges::random_access_range<decltype(v)>);
  static_assert(!std::ranges::sized_range<decltype(v)>);
  auto i = v.begin()+3;
  if (i != v.end() || i-v.begin() != 3) return 1;
  int n = *--i;
  return n + i[-2];
}
