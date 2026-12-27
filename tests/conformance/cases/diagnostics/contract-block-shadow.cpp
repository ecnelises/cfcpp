/* cf-test
purpose = "A shadowing block local cannot justify a capture for an assertion outside its scope."
clauses = ["expr.prim.lambda", "expr.prim.lambda.capture", "dcl.contract.func"]
mode = "diagnose"
code = "E.contract.capture"
years = [26]
*/
int main() {
  int n = 0;
  auto f = [=]() pre(n > 0) { // cf-fail
    { int n = 1; contract_assert(n == 1); }
    return 42;
  };
  return f();
}
