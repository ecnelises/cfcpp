/* cf-test
purpose = "Keep the trailing position in sync on a random-access base whose non-common sentinel gives no size."
clauses = ["range.slide.overview", "range.slide.view", "range.slide.iterator", "range.slide.sentinel"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_slide = 202202 }
*/
#include <ranges>
struct Stop {
  int *p;
  friend bool operator==(int *x, Stop s) { return x == s.p; }
};
int main() {
  int data[]{20, 1, 2, 22};
  auto r = std::ranges::subrange(data + 0, Stop{data+4});
  auto v = r | std::views::slide(2);
  static_assert(std::ranges::random_access_range<decltype(v)>);
  static_assert(!std::ranges::sized_range<decltype(v)>);
  auto a = v.begin(), i = a;
  i += 3;
  if (i != v.end() || i - a != 3) return 1;
  i -= 1;
  if (i == v.end()) return 2;
  return i[0][1] + a[0][0];
}
