/* cf-test
purpose = "A pointer to an rvalue-qualified member function cannot be applied to an lvalue."
clauses = ["expr.mptr.oper"]
mode = "diagnose"
code = "E.member.qualifier"
*/
struct X { int f() && { return 42; } };
int main() {
    X x;
    return (x.*&X::f)(); // cf-fail
}
