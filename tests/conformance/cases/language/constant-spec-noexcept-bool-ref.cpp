/* cf-test
purpose = "An explicit conversion returning a reference to a constant bool can supply the condition."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
constexpr bool b = true;
struct X {
  constexpr explicit operator const bool &() const { return b; }
};
void f() noexcept(X{});
int main() { return noexcept(f()) ? 42 : 1; }
