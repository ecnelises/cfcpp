/* cf-test
purpose = "A shadowing nested generic lambda parameter cannot justify an implicit capture only used by a predicate."
clauses = ["expr.prim.lambda", "dcl.contract.func"]
mode = "diagnose"
code = "E.contract.capture"
years = [26]
*/
int main() {
  int n = 1;
  auto f = [=]() pre(n > 0) { // cf-fail
    return []<class T>(T n) noexcept(true) -> decltype(n) { return n; }(42);
  };
  return f();
}
