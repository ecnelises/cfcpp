/* cf-test
purpose = "Disallow a qualified destructor definition in a friend declaration."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.friend.definition"
*/
struct A {
  ~A();
};
class B {
  friend A::~A() {} // cf-fail
};
int main() { return 42; }
