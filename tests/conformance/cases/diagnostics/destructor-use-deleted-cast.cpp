/* cf-test
purpose = "Reject a class prvalue cast when its destructor is deleted."
clauses = ["class.dtor","expr.cast"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct A {
  A(int) {}
  ~A() = delete;
};
void f() { (A)42; } // cf-fail
