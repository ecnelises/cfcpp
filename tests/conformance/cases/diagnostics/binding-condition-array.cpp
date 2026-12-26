/* cf-test
purpose = "The initializer of a structured binding condition must have non-union class type."
clauses = ["dcl.pre", "dcl.struct.bind", "stmt.pre"]
mode = "diagnose"
code = "E.condition.variable"
years = [26]
*/
void f() {
  int data[2]{};
  if (auto &[a, b] = data) {} // cf-fail
}
