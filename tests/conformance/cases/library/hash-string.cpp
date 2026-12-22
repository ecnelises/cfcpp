/* cf-test
purpose = "Corresponding string and view hashes agree across an embedded null code unit"
clauses = ["basic.string.hash","string.view.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <string>
int main() {
  std::string s("A\0B", 3);
  std::string_view v = s;
  return std::hash<std::string>{}(s) == std::hash<std::string_view>{}(v) ? 42
                                                                         : 1;
}
