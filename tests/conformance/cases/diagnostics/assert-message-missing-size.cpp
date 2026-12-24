/* cf-test
purpose = "Require the size accessor even for a successful assertion."
clauses = ["dcl.pre", "expr.context"]
mode = "diagnose"
code = "E.lookup.member"
years = [26]
*/
struct M {
  const char *data();
};
static_assert(true, M{}); // cf-fail
int main() { return 42; }
