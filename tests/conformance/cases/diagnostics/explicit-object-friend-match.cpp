/* cf-test
purpose = "The object type of a qualified friend must match the original member declaration."
clauses = ["dcl.fct", "class.friend"]
mode = "diagnose"
code = "E.member.definition"
years = [23, 26]
*/
struct S { int f(this const S &); };
struct T {
  friend int S::f(this S &); // cf-fail
};
