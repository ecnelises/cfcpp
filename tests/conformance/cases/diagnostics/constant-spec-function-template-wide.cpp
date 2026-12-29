/* cf-test
purpose = "The argument of a function template may narrow in its exception specification."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<int I> void f() noexcept(I) {}
int main() {
  return noexcept(f<4>()) ? 42 : 1; // cf-fail
}
