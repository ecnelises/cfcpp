/* cf-test
purpose = "A conditional with a selected value of two narrows to bool."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
void f() noexcept(false ? 1 : 2); // cf-fail
int main() { return noexcept(f()) ? 42 : 1; }
