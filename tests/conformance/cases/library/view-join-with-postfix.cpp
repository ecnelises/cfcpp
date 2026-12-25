/* cf-test
purpose = "Postincrement and postdecrement preserve the old active iterator."
clauses = ["range.join.with.overview", "range.join.with.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
int main() {
  int rows[][1]{{1}, {2}};
  auto v = rows | std::views::join_with(5);
  auto i = v.begin();
  auto x = i++;
  auto y = i++;
  auto z = i--;
  return *x == 1 && *y == 5 && *z == 2 && i == y ? 42 : 1;
}
