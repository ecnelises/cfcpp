/* cf-test
purpose = "Concatenate characters, pointers and string operands in both directions."
clauses = ["string.op.plus"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "ABC";
  s += "d";
  auto t = s + 'e';
  auto u = "x" + std::move(t);
  auto v = '0' + u + "1";
  return (v + "!") == "0xABCde1!" ? 42 : 2;
}
