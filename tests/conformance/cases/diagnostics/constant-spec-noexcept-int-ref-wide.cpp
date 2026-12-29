/* cf-test
purpose = "A conversion returning an integer reference does not bypass narrowing."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
constexpr int b = 2;
struct X {
  constexpr operator const int &() const { return b; }
};
void f() noexcept(X{}); // cf-fail
int main() { return noexcept(f()) ? 42 : 1; }
