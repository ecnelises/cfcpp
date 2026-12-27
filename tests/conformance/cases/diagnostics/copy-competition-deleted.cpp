/* cf-test
purpose = "A deleted converting constructor can out-rank the source's conversion function."
clauses = ["over.match.copy", "over.ics.rank", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct A;
struct B { B(A &) = delete; };
struct A { operator B() const; };
void test(A &a) {
  B value = a; // cf-fail
}
