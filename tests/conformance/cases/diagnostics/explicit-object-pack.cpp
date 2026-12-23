/* cf-test
purpose = "Reject a pack declaration for the object itself"
clauses = ["dcl.fct","temp.variadic"]
mode = "diagnose"
code = "E.object.parameter"
years = [23,26]
*/
struct S {
  template <class... T> int f(this T... s); // cf-fail
};
