/* cf-test
purpose = "Use the selected value of a conditional expression, including an unchosen out-of-range arm."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
void f() noexcept(true ? 1 : 2);
int main() { return noexcept(f()) ? 42 : 1; }
