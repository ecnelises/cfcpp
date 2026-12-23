/* cf-test
purpose = "Reject a destructor declaring an object parameter"
clauses = ["dcl.fct","class.dtor"]
mode = "diagnose"
code = "E.object.context"
years = [23,26]
*/
struct S {
  ~S(this S &s); // cf-fail
};
