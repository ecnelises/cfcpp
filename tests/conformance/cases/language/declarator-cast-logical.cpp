/* cf-test
purpose = "Recognize a logical operation after a function-style conversion in a parenthesized initializer."
clauses = ["dcl.ambig.res", "dcl.init", "expr.type.conv"]
mode = "run"
result = 42
*/
int main() {
  int x = 4;
  bool v(bool(x) && x > 3);
  int y(int(x) ? 42 : 0);
  return v ? y : 1;
}
