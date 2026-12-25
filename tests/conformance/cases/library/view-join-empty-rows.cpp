/* cf-test
purpose = "Skip leading, interior and trailing empty ranges in either direction."
clauses = ["range.join.overview", "range.join.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <string>
int main() {
  std::string s[]{"", "", "ab", "", "cd", "", ""};
  auto v = std::views::join(s);
  auto i = v.end();
  std::string reverse;
  while (i != v.begin()) reverse += *--i;
  return reverse == "dcba" && v.front() == 'a' && v.back() == 'd' ? 42 : 1;
}
