/* cf-test
purpose = "The object named by the pointer is no longer within its lifetime."
clauses = ["basic.life","basic.stc.auto"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
int main() {
    int* p;
    { int x = 5; p = &x; }
    return *p; // cf-fail
}
