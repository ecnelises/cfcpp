/* cf-test
purpose = "Reject a return type on a constructor."
clauses = ["class.friend", "class.ctor"]
mode = "diagnose"
code = "E.member.definition"
*/
struct A {
  A();
};
class B {
  friend void A::A(); // cf-fail
};
int main() { return 42; }
