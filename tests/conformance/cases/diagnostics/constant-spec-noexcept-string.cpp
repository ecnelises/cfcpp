/* cf-test
purpose = "A string literal would need a narrowing conversion after array decay."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
void f() noexcept("yes"); // cf-fail
int main() { return noexcept(f()) ? 42 : 1; }
