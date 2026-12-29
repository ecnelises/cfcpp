/* cf-test
purpose = "An explicit functional cast to bool can precede a constant exception condition."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
void f() noexcept(bool(1.0));
int main() { return noexcept(f()) ? 42 : 1; }
