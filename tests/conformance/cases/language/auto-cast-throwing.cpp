/* cf-test
purpose = "Inspect the exception specification of a potentially throwing copy."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
struct C {
  C() = default;
  C(const C &) {}
};
int main() {
  C c;
  static_assert(!noexcept(auto(c)));
  return 42;
}
