/* cf-test
purpose = "A representable unscoped enumerator can make a lambda non-throwing."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
enum E { off, on };
int main() {
  auto f = []() noexcept(on) { return 0; };
  return noexcept(f()) ? 42 : 1;
}
