/* cf-test
purpose = "Reject the selected binding in an explicitly defaulted constructor."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
struct A {
  A() = default; // cf-fail
  const int &r = 42;
};
int main() {
  A a;
  return 0;
}
