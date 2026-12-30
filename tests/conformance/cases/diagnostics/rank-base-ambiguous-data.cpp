/* cf-test
purpose = "Reject an ambiguous data member pointer conversion after selection."
clauses = ["conv.mem", "class.mi"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct B {
  int n;
  int f() { return 42; }
};
struct L : B {};
struct R : B {};
struct D : L, R {};
int pick(int D::*) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&B::n); // cf-fail
}
