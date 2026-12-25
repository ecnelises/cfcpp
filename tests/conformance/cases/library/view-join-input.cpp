/* cf-test
purpose = "Flatten a single-pass stream of strings."
clauses = ["range.join.overview", "range.join.sentinel"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <ranges>
#include <sstream>
#include <string>
int main() {
  std::istringstream stream("aa bb cc");
  auto v = std::views::istream<std::string>(stream) | std::views::join;
  using R = decltype(v);
  static_assert(std::ranges::input_range<R> && !std::ranges::forward_range<R>);
  std::string s;
  for (char c : v) s += c;
  return s == "aabbcc" ? 42 : 1;
}
