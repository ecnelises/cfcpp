/* cf-test
purpose = "An init-capture in a nested closure does not use the same-named enclosing variable in the outer lambda body."
clauses = ["expr.prim.lambda", "expr.prim.lambda.capture", "dcl.contract.func"]
mode = "diagnose"
code = "E.contract.capture"
years = [26]
*/
int main() {
  int n = 1;
  auto f = [=]() pre(n > 0) { // cf-fail
    return [n = 42] { return n; }();
  };
  return f();
}
