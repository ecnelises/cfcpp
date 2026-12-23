/* cf-test
purpose = "Direct invocation from an unrelated caller must still be rejected."
clauses = ["class.copy.ctor","class.protected"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
  A() = default;

protected:
  A(const A &) = default;
};
int main() {
  A a;
  A b = a; // cf-fail
}
