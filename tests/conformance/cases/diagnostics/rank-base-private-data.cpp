/* cf-test
purpose = "A private base member pointer conversion beats an ellipsis and then fails."
clauses = ["conv.mem", "class.access.base"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : private B {};
int pick(int D::*) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&B::n); // cf-fail
}
