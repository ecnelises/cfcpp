/* cf-test
purpose = "Check copy constructor deletion for an lvalue operand."
clauses = ["expr.type.conv", "dcl.type.auto.deduct", "class.copy.ctor"]
mode = "diagnose"
code = "E.copy.deleted"
years = [23, 26]
*/
struct C {
  C() {}
  C(const C &) = delete;
};
int main() {
  C c;
  auto r = auto(c); // cf-fail
  return 42;
}
