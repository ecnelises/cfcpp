/* cf-test
purpose = "Check access to the nominated destructor."
clauses = ["class.friend", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  ~A();
};
class B {
  friend A::~A(); // cf-fail
};
int main() { return 42; }
