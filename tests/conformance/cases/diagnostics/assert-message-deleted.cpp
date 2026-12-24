/* cf-test
purpose = "Reject a deleted message accessor even on success."
clauses = ["dcl.pre", "expr.context"]
mode = "diagnose"
code = "E.overload.deleted"
years = [26]
*/
struct M {
  int size() = delete;
  const char *data();
};
static_assert(true, M{}); // cf-fail
int main() { return 42; }
