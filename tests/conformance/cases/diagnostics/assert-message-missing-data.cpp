/* cf-test
purpose = "Require the data accessor even for a successful assertion."
clauses = ["dcl.pre", "expr.context"]
mode = "diagnose"
code = "E.lookup.member"
years = [26]
*/
struct M {
  unsigned size();
};
static_assert(true, M{}); // cf-fail
int main() { return 42; }
