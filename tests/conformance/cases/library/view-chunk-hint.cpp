/* cf-test
purpose = "Round up a non-exact reserve hint when converting to groups."
clauses = ["range.chunk.overview", "range.chunk.view.fwd"]
mode = "run"
result = 42
hosted = true
reference_requires = { __cpp_lib_ranges_chunk = 202202 }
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
  const auto v = r | std::views::chunk(2);
  static_assert(!std::ranges::sized_range<decltype(v)>);
  return v.reserve_hint();
}
