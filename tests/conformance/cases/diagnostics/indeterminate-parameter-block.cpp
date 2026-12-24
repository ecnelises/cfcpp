/* cf-test
purpose = "Respect a prior block scope function declaration."
clauses = ["dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int main() {
  int f(int);
  return f(42);
}
int f(int n [[indeterminate]]) { return n; } // cf-fail
