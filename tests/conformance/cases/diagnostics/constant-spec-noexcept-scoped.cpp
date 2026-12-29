/* cf-test
purpose = "A scoped enumerator has no implicit conversion to bool."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.type.conversion"
*/
enum class Flag { Yes = 1 };
void f() noexcept(Flag::Yes); // cf-fail
int main() { return noexcept(f()) ? 42 : 1; }
