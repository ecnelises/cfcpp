/* cf-test
purpose = "Concatenation handles all four string operand value categories."
clauses = ["string.op.plus"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  const std::string s = "ab";
  auto t = s + s;
  auto z = t + std::string("12");
  auto y = std::string("s") + z;
  return (std::move(y) + std::move(t)) == "sabab12abab" ? 42 : 2;
}
