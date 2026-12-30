/* cf-test
purpose = "A closure with a capture cannot convert to bool."
clauses = ["expr.prim.lambda.closure"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  auto f = [i = 1]() { return i; };
  return f ? 42 : 0; // cf-fail
}
