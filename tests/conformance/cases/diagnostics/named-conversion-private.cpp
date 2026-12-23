/* cf-test
purpose = "Enforce access control on a named conversion function."
clauses = ["class.conv.fct","expr.ref"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  operator int() const { return 42; }
};
int main() {
  X x;
  return x.operator int(); // cf-fail
}
