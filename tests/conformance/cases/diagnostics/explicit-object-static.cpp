/* cf-test
purpose = "Reject a static member declaring an object parameter"
clauses = ["dcl.fct","class.static.mfct"]
mode = "diagnose"
code = "E.object.qualifier"
years = [23,26]
*/
struct S {
  static void f(this S &s); // cf-fail
};
