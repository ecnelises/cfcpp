/* cf-test
purpose = "Reject evaluated uses of a preceding parameter in a deferred default."
clauses = ["class.mem", "dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
struct S {
  void f(int x, int y = 1 + x); // cf-fail
};
