/* cf-test
purpose = "Validate a dependent field size in a demanded member exception specification."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<typename T> struct X {
  T a;
  int f() noexcept(sizeof(a)); // cf-fail
};
int main() { return noexcept(X<int>{}.f()) ? 42 : 1; }
