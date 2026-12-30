/* cf-test
purpose = "Reject an external reference to an inherited protected enumerator."
clauses = ["class.access", "class.protected"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
protected:
  enum E { v = 42 };
};
struct B : A {};
int main() { return B::v; } // cf-fail
