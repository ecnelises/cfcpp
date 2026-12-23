/* cf-test
purpose = "Check cv-qualifiers on an unused abbreviated template"
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.object.qualifier"
years = [23,26]
*/
struct S {
  int f(this auto &s) const; // cf-fail
};
