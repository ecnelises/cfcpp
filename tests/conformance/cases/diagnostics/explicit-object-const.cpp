/* cf-test
purpose = "Reject a const qualifier after the parameter list"
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.object.qualifier"
years = [23,26]
*/
struct S {
  int f(this S s) const; // cf-fail
};
