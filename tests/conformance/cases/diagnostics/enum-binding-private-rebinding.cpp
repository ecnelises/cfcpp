/* cf-test
purpose = "Respect a private using-declaration for a public base enumerator."
clauses = ["class.access", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
public:
  enum E { v = 42 };
};
struct B : A {
private:
  using A::v;
};
int main() { return B::v; } // cf-fail
