/* cf-test
purpose = "Reject a deleted destructor when binding a converted argument."
clauses = ["class.dtor","dcl.init.ref"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct A {
  A(int) {}
  ~A() = delete;
};
void f(const A &);
int main() { f(1); } // cf-fail
