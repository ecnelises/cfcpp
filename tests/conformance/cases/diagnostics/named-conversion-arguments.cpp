/* cf-test
purpose = "The call cannot supply a non-object argument to a conversion function."
clauses = ["class.conv.fct","expr.ref"]
mode = "diagnose"
code = "E.overload.none"
*/
struct X {
  operator int() const { return 42; }
};
int main() {
  X x;
  return x.operator int(2); // cf-fail
}
