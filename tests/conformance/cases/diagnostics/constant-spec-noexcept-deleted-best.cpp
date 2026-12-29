/* cf-test
purpose = "A deleted exact conversion blocks a weaker viable conversion."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct X {
  constexpr operator int() const { return 1; }
  explicit operator bool() const = delete;
};
void f() noexcept(X{}); // cf-fail
int main() { return noexcept(f()) ? 42 : 1; }
