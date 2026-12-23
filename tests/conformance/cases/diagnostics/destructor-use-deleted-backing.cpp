/* cf-test
purpose = "Require a usable element destructor for a nonempty backing array."
clauses = ["class.dtor","dcl.init.list"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
#include <initializer_list>
struct A {
  A(int) {}
  ~A() = delete;
};
void f() { std::initializer_list<A> il = {42}; } // cf-fail
