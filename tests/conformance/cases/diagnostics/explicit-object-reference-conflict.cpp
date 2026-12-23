/* cf-test
purpose = "Match a ref-unqualified implicit object after removing references"
clauses = ["dcl.fct","basic.scope.scope"]
mode = "diagnose"
code = "E.object.conflict"
years = [23,26]
*/
struct S {
  int f();
  int f(this S &); // cf-fail
};
