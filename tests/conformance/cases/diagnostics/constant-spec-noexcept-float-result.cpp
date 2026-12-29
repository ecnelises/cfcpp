/* cf-test
purpose = "A floating result requires an impermissible standard conversion."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct X {
  constexpr operator double() const { return 1.0; }
};
void f() noexcept(X{}); // cf-fail
int main() { return noexcept(f()) ? 42 : 1; }
