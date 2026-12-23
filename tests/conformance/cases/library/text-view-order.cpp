/* cf-test
purpose = "Compare an owning string with its view in both operand orders."
clauses = ["string.view.comparison","string.cmp"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "a";
  std::string_view v = s;
  return s == v && v == s && (s <=> v) == 0 && (v <=> s) == 0 ? 42 : 1;
}
