/* cf-test
purpose = "Rewritten comparison permits a C string on the left or right."
clauses = ["string.cmp"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "xy";
  return "xy" == s && s < "z" && s != "a" ? 42 : 1;
}
