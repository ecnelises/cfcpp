/* cf-test
purpose = "The promoted right operand of a shift is negative."
clauses = ["expr.shift"]
mode = "vm-ub"
code = "E.vm.ub.shift"
*/
int main() {
    int count = -1;
    return 1 << count; // cf-fail
}
