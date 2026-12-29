/* cf-test
purpose = "A function type cannot use a narrowing integer as its exception specification."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
using F = int() noexcept(42); // cf-fail
int main() { return 0; }
