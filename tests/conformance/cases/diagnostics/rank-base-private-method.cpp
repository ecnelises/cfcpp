/* cf-test
purpose = "Diagnose the private base in a selected member function pointer conversion."
clauses = ["conv.mem", "class.access.base"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : private B {};
int pick(int (D::*)()) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&B::f); // cf-fail
}
