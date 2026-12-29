/* cf-test
purpose = "An explicit conversion inside the operand already produces bool."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
void f() noexcept(static_cast<bool>(42));
int main() { return noexcept(f()) ? 42 : 1; }
