/* cf-test
purpose = "An unqualified non-member friend cannot have an explicit object parameter."
clauses = ["dcl.fct", "class.friend"]
mode = "diagnose"
code = "E.object.context"
years = [23, 26]
*/
struct S {
  friend int f(this S &); // cf-fail
};
