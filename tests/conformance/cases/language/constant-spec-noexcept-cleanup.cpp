/* cf-test
purpose = "A constexpr destructor permits cleanup of the converted temporary."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
struct X {
  constexpr explicit operator bool() const { return true; }
  constexpr ~X() {}
};
void f() noexcept(X{});
int main() { return noexcept(f()) ? 42 : 1; }
