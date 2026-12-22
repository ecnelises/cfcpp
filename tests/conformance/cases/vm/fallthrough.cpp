/* cf-test
purpose = "A non-coroutine function with an int result other than main flows off its end."
clauses = ["stmt.return"]
mode = "vm-ub"
code = "E.vm.ub.missing-return"
*/
int f(int n) { if (n) return 1; } // cf-fail
int main() { return f(0); }
