/* cf-test
purpose = "A variable definition requires an accessible destructor."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  ~X() = default;
};
int main() {
  X x; // cf-fail
}
