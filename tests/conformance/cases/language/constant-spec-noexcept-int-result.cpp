/* cf-test
purpose = "A constexpr conversion to int can return a representable one."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
struct Flag {
  constexpr operator int() const { return 1; }
};
int f() noexcept(Flag{}) { return 0; }
int main() { return noexcept(f()) ? 42 : 1; }
