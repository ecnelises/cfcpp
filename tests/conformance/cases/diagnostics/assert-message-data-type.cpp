/* cf-test
purpose = "Require conversion to a pointer to const char."
clauses = ["dcl.pre", "expr.context"]
mode = "diagnose"
code = "E.type.conversion"
years = [26]
*/
struct M {
  int size();
  const char16_t *data();
};
static_assert(true, M{}); // cf-fail
int main() { return 42; }
