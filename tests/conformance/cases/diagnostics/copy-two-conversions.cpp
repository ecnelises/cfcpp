/* cf-test
purpose = "Reject an implicit scalar conversion followed by a converting constructor in class copy-initialization."
clauses = ["over.match.copy", "over.best.ics"]
mode = "diagnose"
code = "E.overload.none"
*/
struct A { operator int() const; };
struct B { B(int); };
void test(A a) {
  B direct(a);
  B copy = a; // cf-fail
}
