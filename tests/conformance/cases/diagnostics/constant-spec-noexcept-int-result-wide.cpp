/* cf-test
purpose = "Check narrowing after a user-defined conversion returning two."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct Flag {
  constexpr operator int() const { return 2; }
};
int f() noexcept(Flag{}); // cf-fail
int main() { return 0; }
