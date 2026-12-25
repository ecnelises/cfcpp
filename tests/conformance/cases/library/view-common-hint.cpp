/* cf-test
purpose = "A common view forwards the estimate of an unsized range in mutable and const contexts."
clauses = ["range.common.overview", "range.common.view", "range.prim.size.hint"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_reserve_hint = 202502 }
*/
#include <ranges>
struct End {
  int* stop;
  friend constexpr bool operator==(int* p, End e) { return p == e.stop; }
};
struct Input : std::ranges::view_base {
  int* data;
  int* begin() const { return data; }
  End end() const { return End{data + 1}; }
  unsigned reserve_hint() { return 20; }
  unsigned reserve_hint() const { return 22; }
};
int main() {
  int n = 0;
  auto view = std::views::common(Input{{}, &n});
  const auto& cv = view;
  static_assert(!std::ranges::sized_range<decltype(view)>);
  return view.reserve_hint() + cv.reserve_hint();
}
