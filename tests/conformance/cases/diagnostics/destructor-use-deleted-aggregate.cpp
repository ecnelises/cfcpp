/* cf-test
purpose = "Check destruction of an aggregate element even in a scalar new-expression."
clauses = ["class.dtor","dcl.init.aggr"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct A {
  A(int) {}
  ~A() = delete;
};
struct Owner {
  A a;
};
auto p = new Owner{42}; // cf-fail
