/* cf-test
purpose = "An exception leaving a non-throwing function invokes the default terminate handler."
clauses = ["except.terminate"]
mode = "vm-policy"
code = "E.vm.terminate"
*/
void fail() noexcept {
    throw 42; // cf-fail
}
int main() {
    try { fail(); }
    catch (...) { return 1; }
}
