/* cf-test
purpose = "Require access to the destructor of a temporary bound to a reference parameter."
clauses = ["class.dtor","dcl.init.ref"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
  A(int) {}

private:
  ~A() {}
};
void f(const A &);
int main() { f(1); } // cf-fail
