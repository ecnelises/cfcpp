/* cf-test
purpose = "Read the destination after a nested compound assignment finishes."
clauses = ["intro.execution", "expr.ass"]
mode = "run"
result = 42
[cxx26]
clauses = ["intro.execution", "expr.assign"]
*/
int main() {
  unsigned s = 20;
  s += (s += 1);
  return s;
}
