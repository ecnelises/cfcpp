/* cf-test
purpose = "Even a unique shared virtual base disallows this member pointer conversion."
clauses = ["conv.mem", "class.mi"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct L : virtual B {};
struct R : virtual B {};
struct D : L, R {};
int pick(int (D::*)()) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&B::f); // cf-fail
}
