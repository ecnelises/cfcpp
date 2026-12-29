/* cf-test
purpose = "An explicit integer conversion is insufficient in a constructor specifier."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct Flag {
  constexpr explicit operator int() const { return 1; }
};
struct X {
  explicit(Flag{}) X(int); // cf-fail
};
int main() { return 0; }
