/* cf-test
purpose = "Diagnose a tie between a converting constructor and a conversion function during copy-initialization."
clauses = ["over.match.copy", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct A;
struct B { B(A &); };
struct A { operator B(); };
B make(A &a) {
  return a; // cf-fail
}
