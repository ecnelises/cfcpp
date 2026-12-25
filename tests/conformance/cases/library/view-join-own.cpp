/* cf-test
purpose = "Take ownership of a temporary nested container and expose it from an rvalue."
clauses = ["range.join.overview", "range.join.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <ranges>
#include <vector>
#include <string>
int main() {
  auto v = std::views::join(std::vector<std::string>{"ab", "cd"});
  std::string s;
  for (char c : v) s += c;
  auto base = std::move(v).base();
  return s == "abcd" && base.size() == 2 ? 42 : 1;
}
