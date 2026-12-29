/* cf-test
purpose = "An address of a data member narrows in a lambda exception specification."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct A {
  int i;
};
int main() {
  auto f = []() noexcept(&A::i) { return 0; }; // cf-fail
  return !noexcept(f()) ? 42 : 1;
}
