/* cf-test
purpose = "Reject narrowing a decayed function pointer in functional notation."
clauses = ["expr.cast", "conv.func", "expr.type.conv"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int f() { return 1; }
int main() {
  auto u = int(f); // cf-fail
  return 42;
}
