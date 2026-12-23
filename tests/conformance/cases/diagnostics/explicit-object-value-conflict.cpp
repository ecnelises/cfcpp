/* cf-test
purpose = "Reject by-value and implicit object declarations that correspond"
clauses = ["dcl.fct","basic.scope.scope"]
mode = "diagnose"
code = "E.object.conflict"
years = [23,26]
*/
struct S {
  int f();
  int f(this S); // cf-fail
};
