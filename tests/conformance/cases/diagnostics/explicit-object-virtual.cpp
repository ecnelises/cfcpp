/* cf-test
purpose = "Reject a virtual member declaring an object parameter"
clauses = ["dcl.fct","class.virtual"]
mode = "diagnose"
code = "E.object.qualifier"
years = [23,26]
*/
struct S {
  virtual void f(this S &s); // cf-fail
};
