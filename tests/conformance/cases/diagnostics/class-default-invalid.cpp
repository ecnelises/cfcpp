/* cf-test
purpose = "Check an unused non-template default after the closing brace."
clauses = ["class.mem", "dcl.fct.default"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct S {
  void f(int n = missing); // cf-fail
};
