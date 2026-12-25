/* cf-test
purpose = "A reference to the same delimiter element is reused in each gap."
clauses = ["range.join.with.overview", "range.join.with.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
int main() {
  int rows[][1]{{1}, {2}, {3}};
  auto v = rows | std::views::join_with(7);
  auto i = v.begin();
  ++i;
  *i = 6;
  ++i;
  ++i;
  return *i == 6 ? 42 : 1;
}
