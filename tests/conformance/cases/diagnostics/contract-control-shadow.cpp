/* cf-test
purpose = "Do not count a condition variable or its uses in an else branch as references to the outer entity."
clauses = ["expr.prim.lambda", "expr.prim.lambda.capture", "dcl.contract.func", "basic.scope.block"]
years = [26]
mode = "diagnose"
code = "E.contract.capture"
*/
int main() {
  int x = 42;
  auto f = [=]() pre(x == 42) { // cf-fail
    if (int x = 0; x)
      return x;
    else if (!x)
      return x + 42;
    return 1;
  };
  return f();
}
