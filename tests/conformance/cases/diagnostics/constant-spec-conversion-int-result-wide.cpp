/* cf-test
purpose = "A class conversion followed by narrowing is invalid on a conversion operator."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct Flag {
  constexpr operator int() const { return 2; }
};
struct X {
  explicit(Flag{}) operator int() const; // cf-fail
};
int main() { return 0; }
