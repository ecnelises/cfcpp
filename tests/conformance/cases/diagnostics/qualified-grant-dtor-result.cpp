/* cf-test
purpose = "Reject an explicit return type on a destructor."
clauses = ["class.friend", "class.dtor"]
mode = "diagnose"
code = "E.member.definition"
*/
struct A {
  ~A();
};
class B {
  friend void A::~A(); // cf-fail
};
int main() { return 42; }
