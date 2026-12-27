/* cf-test
purpose = "A friend declaration cannot define a qualified explicit object member."
clauses = ["dcl.fct", "class.friend"]
mode = "diagnose"
code = "E.friend.definition"
years = [23, 26]
*/
struct S { int f(this S &); };
struct T {
  friend int S::f(this S &) { return 0; } // cf-fail
};
