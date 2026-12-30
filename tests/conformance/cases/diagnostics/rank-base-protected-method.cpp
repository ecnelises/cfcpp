/* cf-test
purpose = "Check protected inheritance when converting a member function pointer."
clauses = ["conv.mem", "class.access.base"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : protected B {};
int pick(int (D::*)()) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&B::f); // cf-fail
}
