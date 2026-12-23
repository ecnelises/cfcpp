/* cf-test
purpose = "Reject a deleted destructor of a temporary bound by a braced list."
clauses = ["class.dtor","dcl.init.list"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct A {
  A(int) {}
  ~A() = delete;
};
int main() { const A &a = {42}; } // cf-fail
