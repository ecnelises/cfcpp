/* cf-test
purpose = "Use the reference interpretation of a single argument functional cast."
clauses = ["expr.cast", "expr.type.conv"]
mode = "run"
result = 42
*/
int main() {
  int n = 41;
  using R = unsigned &;
  R r = R(n);
  ++r;
  return n;
}
