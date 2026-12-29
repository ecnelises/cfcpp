/* cf-test
purpose = "Lambda exception specifications also reject the value 42."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
int main() {
  auto f = []() noexcept(42) { return 0; }; // cf-fail
  return !noexcept(f()) ? 42 : 1;
}
