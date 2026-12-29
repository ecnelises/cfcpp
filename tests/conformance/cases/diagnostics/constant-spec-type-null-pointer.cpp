/* cf-test
purpose = "A typed null pointer also narrows to bool in a function type."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
using F = int() noexcept(static_cast<int *>(nullptr)); // cf-fail
int main() { return 0; }
