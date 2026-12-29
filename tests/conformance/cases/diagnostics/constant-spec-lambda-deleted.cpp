/* cf-test
purpose = "A lambda cannot call a deleted conversion in its exception specification."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct Flag {
  explicit operator bool() const = delete;
};
int main() {
  auto f = []() noexcept(Flag{}) { return 0; }; // cf-fail
  return !noexcept(f()) ? 42 : 1;
}
