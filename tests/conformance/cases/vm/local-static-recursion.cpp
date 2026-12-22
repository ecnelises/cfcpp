/* cf-test
purpose = "Control re-enters a local static declaration during its own dynamic initialization."
clauses = ["stmt.dcl"]
mode = "vm-ub"
code = "E.vm.ub.recursive-init"
*/
int f() {
    static int x = f(); // cf-fail
    return x;
}
int main() { return f(); }
