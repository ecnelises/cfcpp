/* cf-test
purpose = "An explicitly defaulted constructor keeps the access of its declaration."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  X() = default;
};
int main() {
  X x; // cf-fail
}
