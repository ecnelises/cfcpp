/* cf-test
purpose = "Prefer an exact explicit bool result over an implicit integer result."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
struct X {
  constexpr operator int() const { return 2; }
  constexpr explicit operator bool() const { return true; }
};
void f() noexcept(X{});
int main() { return noexcept(f()) ? 42 : 1; }
