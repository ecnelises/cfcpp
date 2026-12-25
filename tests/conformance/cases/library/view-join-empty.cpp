/* cf-test
purpose = "An empty outer range produces no values."
clauses = ["range.join.overview", "range.join.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <string>
int main() {
  auto v = std::views::empty<std::string> | std::views::join;
  return v.begin() == v.end() && v.empty() ? 42 : 1;
}
