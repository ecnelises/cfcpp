/* cf-test
purpose = "Class data members are private by default."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  int n;
};
int main() {
  X x{};
  return x.n; // cf-fail
}
