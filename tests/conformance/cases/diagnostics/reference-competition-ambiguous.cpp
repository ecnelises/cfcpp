/* cf-test
purpose = "Reject ambiguous construction of a temporary for reference binding."
clauses = ["dcl.init.ref", "over.match.copy", "over.match.ref"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct A;
struct B { B(A &); };
struct A { operator B(); };
void take(const B &);
void test(A &a) {
  take(a); // cf-fail
}
