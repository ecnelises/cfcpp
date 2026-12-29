/* cf-test
purpose = "The conversion itself must participate in constant evaluation."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct Flag {
  explicit operator bool() const { return true; }
};
int f() noexcept(Flag{}); // cf-fail
int main() { return 0; }
