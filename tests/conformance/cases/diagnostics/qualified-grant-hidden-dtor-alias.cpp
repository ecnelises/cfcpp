/* cf-test
purpose = "Reject an inaccessible destructor qualifier even when it aliases a public class."
clauses = ["class.access", "class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
  ~A();
};
class O {
  using Alias = A;
};
class B {
  friend O::Alias::~A(); // cf-fail
};
int main() { return 42; }
