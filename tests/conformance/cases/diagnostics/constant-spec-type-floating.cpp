/* cf-test
purpose = "Even the floating value one is a narrowing conversion in a function type."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
using F = int() noexcept(1.0); // cf-fail
int main() { return 0; }
