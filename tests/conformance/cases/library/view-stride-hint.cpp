/* cf-test
purpose = "Round up an approximate size even when the base has no size operation."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "run"
result = 42
hosted = true
reference_requires = { __cpp_lib_ranges_stride = 202207 }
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
  unsigned reserve_hint() const { return 83; }
};
int main() {
  R r{};
  const auto v = r | std::views::stride(2);
  static_assert(!std::ranges::sized_range<decltype(v)>);
  return v.reserve_hint();
}
