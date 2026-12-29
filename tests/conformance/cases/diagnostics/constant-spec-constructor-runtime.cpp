/* cf-test
purpose = "A runtime bool conversion is not constant in a constructor specifier."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct Flag {
  explicit operator bool() const { return true; }
};
struct X {
  explicit(Flag{}) X(int); // cf-fail
};
int main() { return 0; }
