/* cf-test
purpose = "A scoped enumeration does not implicitly convert in an explicit-specifier."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.type.conversion"
*/
enum class Flag { Yes = 1 };
struct A {
  explicit(Flag::Yes) A(int); // cf-fail
};
int main() { return 42; }
