/* cf-test
purpose = "Check access on the selected conversion."
clauses = ["over.built", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class C {
  operator int() const { return 42; }
};
int main() { return +C{}; } // cf-fail
