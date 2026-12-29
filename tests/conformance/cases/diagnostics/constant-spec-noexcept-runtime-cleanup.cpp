/* cf-test
purpose = "A temporary with a runtime destructor cannot complete constant evaluation."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  constexpr explicit operator bool() const { return true; }
  ~X() {}
};
void f() noexcept(X{}); // cf-fail
int main() { return noexcept(f()) ? 42 : 1; }
