/* cf-test
purpose = "A private member cannot be named when forming a pointer to member."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  int n = 42;
};
int main() {
  auto p = &X::n; // cf-fail
}
