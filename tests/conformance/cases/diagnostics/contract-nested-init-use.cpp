/* cf-test
purpose = "The initializer of a nested init-capture can still require capture of an outer variable solely for an assertion."
clauses = ["expr.prim.lambda", "expr.prim.lambda.capture", "dcl.contract.func"]
mode = "diagnose"
code = "E.contract.capture"
years = [26]
*/
int main() {
  int n = 1;
  auto f = [=]() pre([n = n] { return n > 0; }()) { // cf-fail
    return 42;
  };
  return f();
}
