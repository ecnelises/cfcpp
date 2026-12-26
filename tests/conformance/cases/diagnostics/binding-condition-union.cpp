/* cf-test
purpose = "Even a union with an explicit conversion to bool cannot be the decision object of a structured binding."
clauses = ["dcl.pre", "dcl.struct.bind", "stmt.pre"]
mode = "diagnose"
code = "E.condition.variable"
years = [26]
*/
union Number {
  int n;
  explicit operator bool() const { return n; }
};
void f() {
  if (auto [a] = Number{42}) {} // cf-fail
}
