/* cf-test
purpose = "Call string and view comparison functions by their qualified names."
clauses = ["string.view.comparison", "string.cmp", "over.match.oper"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string a("abc");
  std::string b("abcd");
  std::string_view v = a;
  static_assert(noexcept(std::operator==(a, b)));
  static_assert(noexcept(std::operator<=>(v, v)));
  static_assert(!noexcept(std::operator==(a, "abc")));
  return std::operator==(a, "abc") && !std::operator==(a, b) &&
                 std::operator==(v, a) && std::operator<=>(v, b) < 0 &&
                 std::operator<=>(b, a) > 0 && std::operator<=>(b, "abcd") == 0
             ? 42
             : 1;
}
