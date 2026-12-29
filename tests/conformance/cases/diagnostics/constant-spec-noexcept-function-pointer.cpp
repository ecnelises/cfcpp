/* cf-test
purpose = "Naming a function in noexcept does not query its exception specification."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
void g();
void f() noexcept(g); // cf-fail
int main() { return noexcept(f()) ? 42 : 1; }
