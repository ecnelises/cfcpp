/* cf-test
purpose = "Reject a constructor declaring an object parameter"
clauses = ["dcl.fct","class.ctor"]
mode = "diagnose"
code = "E.object.context"
years = [23,26]
*/
struct S {
  S(this S &s); // cf-fail
};
