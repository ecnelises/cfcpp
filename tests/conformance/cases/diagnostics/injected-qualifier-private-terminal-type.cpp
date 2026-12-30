/* cf-test
purpose = "Retain access checks on the terminal nested type after an injected class name."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class C {
  using I = int;
};
int main() {
  C::C::I i = 42; // cf-fail
  return i;
}
