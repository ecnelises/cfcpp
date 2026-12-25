/* cf-test
purpose = "A temporary source and temporary delimiter stay alive until base extraction."
clauses = ["range.join.with.overview", "range.join.with.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
#include <vector>
#include <string>
int main() {
  auto v = std::views::join_with(std::vector<std::string>{"a", "b"}, std::string(".."));
  std::string s;
  for (char c : v) s += c;
  auto base = std::move(v).base();
  return s == "a..b" && base.size() == 2 ? 42 : 1;
}
