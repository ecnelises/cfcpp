/* cf-test
purpose = "A qualified static data member must be accessible before constant folding."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  static constexpr int n = 42;
};
int main() {
  return X::n; // cf-fail
}
