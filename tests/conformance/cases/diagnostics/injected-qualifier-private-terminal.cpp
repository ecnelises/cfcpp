/* cf-test
purpose = "Retain access checks on the terminal static member after an injected class name."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class C {
  static constexpr int v = 42;
};
int main() { return C::C::v; } // cf-fail
