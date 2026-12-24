/* cf-test
purpose = "A result binding must not redeclare a lambda init-capture."
clauses = ["basic.scope.contract", "dcl.contract.res", "expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.contract.result"
years = [26]
*/
int main() {
  auto f = [n = 1]() post(n : n > 0) { return n; }; // cf-fail
  return f();
}
