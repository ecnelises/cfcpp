/* cf-test
purpose = "A public using-declaration does not let an unrelated function invoke a protected constructor"
clauses = ["class.inhctor.init", "class.protected", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base {
protected:
  Base(int) {}
};
struct Middle : Base { using Base::Base; };
struct Derived : Middle { using Middle::Middle; };
int main() {
  Derived d(42); // cf-fail
}
