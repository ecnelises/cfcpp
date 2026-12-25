/* cf-test
purpose = "Demand a prvalue inner range only after consuming the preceding delimiter."
clauses = ["range.join.with.overview", "range.join.with.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
int main() {
  int rows[]{1, 2};
  int calls = 0;
  auto v = rows | std::views::transform([&](int i) {
    ++calls;
    return std::views::single(i);
  }) | std::views::join_with(8);
  auto i = v.begin();
  ++i;
  if (*i != 8 || calls != 1) return 1;
  return *++i == 2 && calls == 2 ? 42 : 2;
}
