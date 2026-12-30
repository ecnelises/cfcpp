/* cf-test
purpose = "Generic call parameters cannot be deduced from bool."
clauses = ["expr.prim.lambda.closure"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  auto f = [](auto) {};
  return f ? 42 : 0; // cf-fail
}
