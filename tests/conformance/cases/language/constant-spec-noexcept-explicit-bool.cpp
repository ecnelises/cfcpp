/* cf-test
purpose = "An explicit constexpr conversion to bool is a candidate for noexcept."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
struct Flag {
  constexpr explicit operator bool() const { return true; }
};
int f() noexcept(Flag{}) { return 0; }
int main() { return noexcept(f()) ? 42 : 1; }
