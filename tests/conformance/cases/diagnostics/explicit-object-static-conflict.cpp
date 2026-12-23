/* cf-test
purpose = "Reject a static member with matching non-object parameters"
clauses = ["dcl.fct","basic.scope.scope"]
mode = "diagnose"
code = "E.object.conflict"
years = [23,26]
*/
struct S {
  static int f(int);
  int f(this S &, int); // cf-fail
};
