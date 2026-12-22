/* cf-test
purpose = "The second operand of integer division has value zero."
clauses = ["expr.mul"]
mode = "vm-ub"
code = "E.vm.ub.division"
*/
int main() {
    int n = 0;
    return 4 / n; // cf-fail
}
