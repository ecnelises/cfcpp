/* cf-test
purpose = "Reject a default argument for the object"
clauses = ["dcl.fct","dcl.fct.default"]
mode = "diagnose"
code = "E.object.parameter"
years = [23,26]
*/
struct S {
  void f(this S s = S{}); // cf-fail
};
