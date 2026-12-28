/* cf-test
purpose = "A runtime argument prevents immediate evaluation of a generic lambda."
clauses = ["basic.types.general", "expr.const.imm", "expr.prim.lambda.closure"]
years = [26]
mode = "diagnose"
code = "E.constexpr"
*/
auto f = [](auto, int n) { return n; };
int main() {
  int n = 42;
  return f(^^int, n); // cf-fail
}
