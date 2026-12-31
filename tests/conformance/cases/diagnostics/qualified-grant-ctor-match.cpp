/* cf-test
purpose = "Reject a grant when no constructor has the given signature."
clauses = ["class.friend", "class.ctor"]
mode = "diagnose"
code = "E.member.definition"
*/
struct A {
  A(int);
};
class B {
  friend A::A(); // cf-fail
};
int main() { return 42; }
