/* cf-test
purpose = "A use in a lambda body can justify capture for the precondition."
clauses = ["dcl.contract.func", "expr.prim.lambda"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int n = 42;
  auto f = [=] pre(n > 0) { return n; };
  return f();
}
