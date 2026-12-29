/* cf-test
purpose = "Do not expose a local used in the parameter type to an evaluated use without capture."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  int n = 40;
  auto f = [](decltype(n) x) { return n + x; }; // cf-fail
  return f(2);
}
