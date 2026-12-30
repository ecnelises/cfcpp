/* cf-test
purpose = "Apply access to the class binding of a namespace enumerator."
clauses = ["class.access", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
enum E { v = 42 };
struct A {
private:
  using E::v;
};
int main() { return A::v; } // cf-fail
