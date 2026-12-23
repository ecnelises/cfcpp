/* cf-test
purpose = "Reject a discarded static cast result with a deleted destructor."
clauses = ["class.dtor","expr.static.cast"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct A {
  A(int) {}
  ~A() = delete;
};
void f() { static_cast<A>(42); } // cf-fail
