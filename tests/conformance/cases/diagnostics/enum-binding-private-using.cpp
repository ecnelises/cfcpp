/* cf-test
purpose = "Reject a using-declaration for an inaccessible enumerator."
clauses = ["class.access", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  enum E { v = 42 };
};
struct B : A {
  using A::v; // cf-fail
};
int main() { return B::v; }
