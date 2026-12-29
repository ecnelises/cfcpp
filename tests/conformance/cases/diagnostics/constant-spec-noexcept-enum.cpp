/* cf-test
purpose = "The value of an unscoped enumeration can be too large for bool."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
enum E { on = 2 };
int f() noexcept(on); // cf-fail
int main() { return 0; }
