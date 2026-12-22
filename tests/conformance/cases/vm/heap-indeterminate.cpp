/* cf-test
purpose = "An uninitialized dynamically allocated int retains indeterminate bytes in all selected editions."
clauses = ["basic.indet","expr.new"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
int main() {
    int* p = new int;
    return *p; // cf-fail
}
