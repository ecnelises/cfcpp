/* cf-test
purpose = "Convert a mutable iterator to a const iterator at both a value and end."
clauses = ["range.join.overview", "range.join.iterator"]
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
  const auto &c = v;
  decltype(c.begin()) i = v.begin();
  decltype(c.end()) last = v.end();
  static_assert(std::same_as<decltype(*i), const char &>);
  return *i == 'a' && last == c.end() && *--last == 'd' ? 42 : 1;
}
