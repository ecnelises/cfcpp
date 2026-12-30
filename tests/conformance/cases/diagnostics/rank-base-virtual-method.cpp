/* cf-test
purpose = "Do not convert a member function pointer through a virtual base."
clauses = ["conv.mem", "class.mi"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : virtual B {};
int pick(int (D::*)()) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&B::f); // cf-fail
}
