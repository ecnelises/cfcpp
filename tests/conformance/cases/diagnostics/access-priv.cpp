/* cf-test
purpose = "Outside code cannot call a private member function."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  int f() { return 42; }
};
int main() {
  X x;
  return x.f(); // cf-fail
}
