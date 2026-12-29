/* cf-test
purpose = "Forming a dependent function type checks its substituted exception specification."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<class T> using F = void() noexcept(sizeof(T)); // cf-fail
int main() {
  F<int> *p = nullptr;
  return noexcept(p()) ? 42 : 1;
}
