/* cf-test
purpose = "Concatenate a string with a view in both directions."
clauses = ["string.op.plus"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <string>
int main() {
  std::string s = "abc";
  std::string_view v = "def";
  auto t = s + v;
  auto z = v + s;
  return t == "abcdef" && z == "defabc" ? 42 : 1;
}
