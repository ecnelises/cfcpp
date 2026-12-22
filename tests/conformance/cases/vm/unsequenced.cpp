/* cf-test
purpose = "A side effect on a scalar is unsequenced relative to another read of the same scalar."
clauses = ["intro.execution"]
mode = "vm-ub"
code = "E.vm.ub.unsequenced"
*/
int main() {
    int i = 1;
    return i++ + i; // cf-fail
}
