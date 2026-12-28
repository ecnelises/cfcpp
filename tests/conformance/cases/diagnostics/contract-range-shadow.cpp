/* cf-test
purpose = "Keep an expansion variable local when checking implicit captures in a precondition."
clauses = ["expr.prim.lambda", "expr.prim.lambda.capture", "dcl.contract.func", "stmt.expand", "basic.scope.pdecl"]
years = [26]
mode = "diagnose"
code = "E.contract.capture"
*/
int main() {
  int x = 42;
  auto f = [=]() pre(x == 42) { // cf-fail
    int items[] = {42};
    template for (auto x : items) { return x; }
    return 0;
  };
  return f();
}
