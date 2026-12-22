/* cf-test
purpose = "The operands of pointer subtraction refer to distinct complete objects."
clauses = ["expr.add"]
mode = "vm-ub"
code = "E.vm.ub.pointer-difference"
*/
int main() {
    int a = 1, b = 2;
    return &a - &b; // cf-fail
}
