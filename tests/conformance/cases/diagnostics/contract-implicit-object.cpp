/* cf-test
purpose = "The implicit object is const in a member precondition."
clauses = ["expr.prim.this"]
mode = "diagnose"
code = "E.type.modify"
years = [26]
*/
struct X {
  int n;
  int f() pre(++n); // cf-fail
};
