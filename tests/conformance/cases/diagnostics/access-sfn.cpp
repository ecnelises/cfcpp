/* cf-test
purpose = "Taking the address of a static member function requires access."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  static int f() { return 1; }
};
int main() {
  auto p = &X::f; // cf-fail
  return p();
}
