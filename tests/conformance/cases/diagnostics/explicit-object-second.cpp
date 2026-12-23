/* cf-test
purpose = "Reject this on a non-initial parameter"
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.object.position"
years = [23,26]
*/
struct S {
  int f(int n, this S &s); // cf-fail
};
