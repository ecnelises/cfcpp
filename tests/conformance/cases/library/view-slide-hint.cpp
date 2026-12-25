/* cf-test
purpose = "Subtract one less than the width from the reserve hint, clamping too-small estimates to zero."
clauses = ["range.slide.overview", "range.slide.view", "range.slide.iterator"]
mode = "run"
result = 42
hosted = true
reference_requires = { __cpp_lib_ranges_slide = 202202 }
years = [26]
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
  unsigned reserve_hint() const { return 43; }
};
int main() {
  R r{};
  auto v = r | std::views::slide(2);
  static_assert(!std::ranges::sized_range<decltype(v)>);
  auto w = r | std::views::slide(44);
  return w.reserve_hint() ? 0 : v.reserve_hint();
}
