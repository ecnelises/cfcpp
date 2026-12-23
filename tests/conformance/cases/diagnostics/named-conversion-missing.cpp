/* cf-test
purpose = "The named conversion must match the requested result exactly."
clauses = ["class.conv.fct","expr.ref"]
mode = "diagnose"
code = "E.lookup.member"
*/
struct X {
  operator int() const { return 42; }
};
int main() {
  X x;
  return x.operator long(); // cf-fail
}
