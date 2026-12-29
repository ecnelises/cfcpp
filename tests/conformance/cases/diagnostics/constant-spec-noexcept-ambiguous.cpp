/* cf-test
purpose = "Diagnose equally ranked conversions before checking either constant result."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct X {
  constexpr operator long() const { return 2; }
  constexpr operator unsigned() const { return 1; }
};
void f() noexcept(X{}); // cf-fail
int main() { return noexcept(f()) ? 42 : 1; }
