/* cf-test
purpose = "Skip the left operand when the right operand throws."
clauses = ["intro.execution", "expr.ass"]
mode = "run"
result = 42
[cxx26]
clauses = ["intro.execution", "expr.assign"]
*/
int called = 0;
int x = 42;
int &lhs() {
  ++called;
  return x;
}
int rhs() { throw 1; }
int main() {
  try {
    lhs() += rhs();
  } catch (int) {
    return x - called;
  }
  return 0;
}
