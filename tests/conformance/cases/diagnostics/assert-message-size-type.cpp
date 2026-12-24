/* cf-test
purpose = "Require a size convertible to size_t."
clauses = ["dcl.pre", "expr.context"]
mode = "diagnose"
code = "E.type.conversion"
years = [26]
*/
struct M {
  void size();
  const char *data();
};
static_assert(true, M{}); // cf-fail
int main() { return 42; }
