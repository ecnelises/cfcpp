/* cf-test
purpose = "A reference cannot materialize a temporary through the selected deleted constructor."
clauses = ["dcl.init.ref", "over.match.copy", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct A;
struct B { B(A &) = delete; };
struct A { operator B() const; };
void test(A &a) {
  B &&value = a; // cf-fail
}
