/* cf-test
purpose = "Diagnose a default argument that requires itself."
clauses = ["class.mem", "dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
struct S {
  static int f(int x = f()); // cf-fail
};
