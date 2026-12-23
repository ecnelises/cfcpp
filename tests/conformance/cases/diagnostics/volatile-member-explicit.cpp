/* cf-test
purpose = "Compare volatile on corresponding explicit and implicit object declarations"
clauses = ["class.mfct","basic.scope.scope"]
mode = "diagnose"
code = "E.object.conflict"
years = [23,26]
*/
struct S {
  int f() volatile;
  int f(this volatile S &); // cf-fail
};
