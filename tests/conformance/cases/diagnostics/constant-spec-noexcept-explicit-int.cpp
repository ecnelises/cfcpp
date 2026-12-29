/* cf-test
purpose = "Explicit operator int is not a contextual bool conversion."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct Flag {
  constexpr explicit operator int() const { return 1; }
};
int f() noexcept(Flag{}); // cf-fail
int main() { return 0; }
