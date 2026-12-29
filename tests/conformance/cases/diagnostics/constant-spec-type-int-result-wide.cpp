/* cf-test
purpose = "A function type also checks the value after user-defined conversion."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct Flag {
  constexpr operator int() const { return 2; }
};
using F = int() noexcept(Flag{}); // cf-fail
int main() { return 0; }
