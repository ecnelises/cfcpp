/* cf-test
purpose = "Check potential invocation for an object bound to a local rvalue reference."
clauses = ["class.dtor","dcl.init.ref"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct A {
  A(int) {}
  ~A() = delete;
};
int main() { A &&a = 42; } // cf-fail
