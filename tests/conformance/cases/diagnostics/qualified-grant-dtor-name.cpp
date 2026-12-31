/* cf-test
purpose = "Require the destructor name to match its qualifier."
clauses = ["class.friend", "class.dtor"]
mode = "diagnose"
code = "E.member.definition"
*/
struct A {
  ~A();
};
class B {
  friend A::~B(); // cf-fail
};
int main() { return 42; }
