/* cf-test
purpose = "Converting a user-defined pointer result to bool would narrow."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
inline int n;
struct X {
  constexpr operator int *() const { return &n; }
};
void f() noexcept(X{}); // cf-fail
int main() { return noexcept(f()) ? 42 : 1; }
