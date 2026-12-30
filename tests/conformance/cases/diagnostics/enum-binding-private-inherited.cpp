/* cf-test
purpose = "Preserve private access when an external caller names a derived class."
clauses = ["class.access", "class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  enum E { v = 42 };
};
struct B : A {};
int main() { return B::v; } // cf-fail
