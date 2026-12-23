/* cf-test
purpose = "A non-const conversion member cannot be called on a const object."
clauses = ["class.conv.fct","expr.ref"]
mode = "diagnose"
code = "E.overload.none"
*/
struct X {
  operator int() { return 42; }
};
int main() {
  const X x;
  return x.operator int(); // cf-fail
}
