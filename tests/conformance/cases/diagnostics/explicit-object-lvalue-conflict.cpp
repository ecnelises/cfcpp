/* cf-test
purpose = "Reject corresponding implicit and explicit lvalue object declarations"
clauses = ["dcl.fct","basic.scope.scope"]
mode = "diagnose"
code = "E.object.conflict"
years = [23,26]
*/
struct S {
  int f() &;
  int f(this S &); // cf-fail
};
