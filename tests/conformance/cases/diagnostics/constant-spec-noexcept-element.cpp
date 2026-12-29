/* cf-test
purpose = "An lvalue-to-rvalue conversion does not exempt an array element from representability."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
constexpr int b[2] = {0, 9};
void f() noexcept(b[1]); // cf-fail
int main() { return noexcept(f()) ? 42 : 1; }
