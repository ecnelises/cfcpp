/* cf-test
purpose = "Applying a null data member pointer is undefined before storage is accessed."
clauses = ["expr.mptr.oper"]
mode = "vm-ub"
code = "E.vm.ub.null-member"
*/
struct X { int a; };
int main() {
    X x{1};
    int X::*p = nullptr;
    return x.*p; // cf-fail
}
