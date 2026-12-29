/* cf-test
purpose = "Retain false from the better conversion even when another candidate returns two."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
struct X {
  constexpr operator int() const { return 2; }
  constexpr explicit operator bool() const { return false; }
};
void f() noexcept(X{});
int main() { return !noexcept(f()) ? 42 : 1; }
