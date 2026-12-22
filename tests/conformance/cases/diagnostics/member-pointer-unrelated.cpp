/* cf-test
purpose = "Applying a data member pointer requires the declared class or an unambiguous accessible derived object."
clauses = ["expr.mptr.oper"]
mode = "diagnose"
code = "E.member.base"
*/
struct A { int x; };
struct B { int x; };
int main() {
    B b{42};
    return b.*&A::x; // cf-fail
}
