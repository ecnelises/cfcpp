/* cf-test
purpose = "Retain a pointer to a function parameter and a default expression involving a bitwise operator."
clauses = ["dcl.ambig.res", "dcl.init", "expr.type.conv"]
mode = "run"
result = 42
*/
int twice(int i) { return 2 * i; }
int apply(int (*fn)(int), int n) { return fn(n); }
int main() {
  int apply(int (*fn)(int), int(n) = int(85) & 63);
  return apply(twice);
}
