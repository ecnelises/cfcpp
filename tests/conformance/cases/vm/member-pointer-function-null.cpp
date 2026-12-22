/* cf-test
purpose = "An indirect member call must reject a null member pointer before dispatch."
clauses = ["expr.mptr.oper"]
mode = "vm-ub"
code = "E.vm.ub.null-member"
*/
struct X { int f() { return 0; } };
int main() {
    X x;
    int (X::*p)() = nullptr;
    return (x.*p)(); // cf-fail
}
