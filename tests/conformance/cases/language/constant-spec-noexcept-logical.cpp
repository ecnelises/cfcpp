/* cf-test
purpose = "The operands of logical conjunction retain ordinary contextual conversions."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
inline int x;
void f() noexcept((&x) && 42);
int main() { return noexcept(f()) ? 42 : 1; }
