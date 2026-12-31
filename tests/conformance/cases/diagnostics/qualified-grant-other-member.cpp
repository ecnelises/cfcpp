/* cf-test
purpose = "Keep destructor friendship distinct from constructor access."
clauses = ["class.friend", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
  A();
  ~A();
};
class B {
  friend A::~A();
  static constexpr int n = 42;
};
A::A() { int n = B::n; } // cf-fail
int main() { return 42; }
