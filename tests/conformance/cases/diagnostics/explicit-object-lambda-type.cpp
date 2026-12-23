/* cf-test
purpose = "Reject an unrelated object type for a capturing lambda"
clauses = ["dcl.fct","expr.prim.lambda.closure"]
mode = "diagnose"
code = "E.object.lambda"
years = [23,26]
*/
int main() {
  int x = 1;
  auto f = [x](this int) { return x; }; // cf-fail
}
