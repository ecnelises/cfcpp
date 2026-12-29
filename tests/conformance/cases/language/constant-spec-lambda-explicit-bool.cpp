/* cf-test
purpose = "A lambda can obtain its exception specification through explicit operator bool."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
struct Flag {
  constexpr explicit operator bool() const { return true; }
};
int main() {
  auto f = []() noexcept(Flag{}) { return 0; };
  return noexcept(f()) ? 42 : 1;
}
