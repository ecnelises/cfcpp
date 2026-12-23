/* cf-test
purpose = "Reject a direct call of a deleted conversion."
clauses = ["class.conv.fct","expr.ref"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct X {
  operator int() const = delete;
};
int main() {
  X x;
  return x.operator int(); // cf-fail
}
