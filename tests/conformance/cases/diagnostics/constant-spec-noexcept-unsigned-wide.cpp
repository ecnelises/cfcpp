/* cf-test
purpose = "Check all bits of an unsigned long long before conversion to bool."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
void f() noexcept(0x100000000ULL); // cf-fail
int main() { return noexcept(f()) ? 42 : 1; }
