/* cf-test
purpose = "Zero produces a potentially throwing function."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
int f() noexcept(0) { return 0; }
int main() { return !noexcept(f()) ? 42 : 1; }
