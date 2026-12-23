/* cf-test
purpose = "Check potential invocation of the complete destructor in a delegating constructor."
clauses = ["class.dtor","class.base.init"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct A {
  A(int) {}
  ~A() = delete;
  A() : A(42) {} // cf-fail
};
