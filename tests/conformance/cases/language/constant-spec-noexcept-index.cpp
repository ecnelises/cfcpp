/* cf-test
purpose = "Permit a constant subscript with a representable value rather than converting the array address."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
constexpr int b[2] = {0, 1};
void f() noexcept(b[1]);
int main() { return noexcept(f()) ? 42 : 1; }
