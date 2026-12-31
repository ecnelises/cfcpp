/* cf-test
purpose = "Reject a destructor with a parameter."
clauses = ["class.friend", "class.dtor"]
mode = "diagnose"
code = "E.dtor.signature"
*/
struct A {
  ~A();
};
class B {
  friend A::~A(int); // cf-fail
};
int main() { return 42; }
