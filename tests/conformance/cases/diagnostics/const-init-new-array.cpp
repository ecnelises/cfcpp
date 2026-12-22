/* cf-test
purpose = "A new-expression cannot leave const scalar array elements uninitialized"
clauses = ["dcl.init","expr.new"]
mode = "diagnose"
code = "E.init.const"
*/
int main() {
  auto p = new const int[2]; // cf-fail
}
