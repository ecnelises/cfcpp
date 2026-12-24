/* cf-test
purpose = "Respect the bounds of the character subobject."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
struct M {
  char c;
  int n;
  constexpr auto size() const { return 2; }
  constexpr const char *data() const { return &c; }
};
static_assert(false, M{'a', 1}); // cf-fail
int main() { return 42; }
