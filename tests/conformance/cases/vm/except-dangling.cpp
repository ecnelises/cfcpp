/* cf-test
purpose = "A reference into a destroyed exception object does not extend its lifetime beyond the handler."
clauses = ["except.throw","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
int main() {
    int* p;
    try { throw 42; } catch (int& x) { p = &x; }
    return *p; // cf-fail
}
