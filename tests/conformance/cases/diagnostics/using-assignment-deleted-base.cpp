/* cf-test
purpose = "A const subobject deletes the selected base operation."
clauses = ["class.copy.assign"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct B {
  const int n;
};
struct C : B {
  using B::operator=;
};
int main() {
  C c{{0}};
  c = B{42}; // cf-fail
  return c.n;
}
