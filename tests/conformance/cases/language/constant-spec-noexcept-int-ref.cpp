/* cf-test
purpose = "Read a representable integer through a reference returned by a conversion function."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
constexpr int b = 1;
struct X {
  constexpr operator const int &() const { return b; }
};
void f() noexcept(X{});
int main() { return noexcept(f()) ? 42 : 1; }
