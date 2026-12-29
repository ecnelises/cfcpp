/* cf-test
purpose = "A negative integer cannot be represented by bool."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
int f() noexcept(-1); // cf-fail
int main() { return 0; }
