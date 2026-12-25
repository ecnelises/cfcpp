/* cf-test
purpose = "Empty inner ranges alone also give an empty joined view."
clauses = ["range.join.overview", "range.join.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <string>
int main() {
  std::string s[5];
  std::ranges::join_view v(s);
  return v.empty() && v.begin() == v.end() ? 42 : 1;
}
