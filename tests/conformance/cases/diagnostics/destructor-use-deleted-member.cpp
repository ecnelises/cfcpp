/* cf-test
purpose = "Require an available member destructor in a user-provided constructor."
clauses = ["class.dtor","class.base.init"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct A {
  A(int) {}
  ~A() = delete;
};
struct Owner {
  A a;
  Owner() : a(42) {} // cf-fail
};
